// MB102-style breadboard power supply module – Wokwi custom chip
//
// Real module: DC input (6.5–12 V) -> AMS1117-5.0 -> 5 V,
//              5 V -> AMS1117-3.3 -> 3.3 V,
//              power switch, green power LED, and one jumper per rail
//              (OFF / 3.3 V / 5 V).
//
// Wokwi is a logic simulator, so the rails are DIGITAL outputs (HIGH = rail
// is up and in regulation). The exact rail voltages are printed to the chip
// console. VMON outputs VIN/3 as an analog level (like a 20k/10k divider) so
// an Arduino can measure the battery on A0.
#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define DROPOUT      1.1f   // AMS1117 dropout voltage
#define VIN_MAX      12.0f  // above this the regulators overheat
#define VMON_DIVIDER 3.0f

typedef struct {
  pin_t vin, gnd_in, vmon, pwr_led, rail_a, rail_b;
  uint32_t power_attr, rail_a_attr, rail_b_attr;
  int last_key;
} chip_state_t;

static const char *sel_name(int sel) {
  return sel == 2 ? "5V" : (sel == 1 ? "3.3V" : "OFF");
}

// Returns the actual rail voltage for a jumper setting.
static float rail_v(int sel, float v5, float v33) {
  return sel == 2 ? v5 : (sel == 1 ? v33 : 0.0f);
}

// A rail counts as "up" when it is within 10 % of its nominal voltage.
static bool rail_ok(int sel, float v) {
  if (sel == 0) return false;
  float nominal = (sel == 2) ? 5.0f : 3.3f;
  return v >= 0.9f * nominal;
}

static float clampf(float v, float lo, float hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}

static void update(void *user_data) {
  chip_state_t *c = (chip_state_t *)user_data;

  float vin    = pin_adc_read(c->vin);
  bool  gnd_ok = pin_read(c->gnd_in) == LOW;  // battery "-" connected?
  bool  sw_on  = attr_read(c->power_attr) != 0;
  int   sa     = (int)attr_read(c->rail_a_attr);
  int   sb     = (int)attr_read(c->rail_b_attr);
  bool  over   = vin > VIN_MAX;

  float v5 = 0.0f, v33 = 0.0f;
  if (sw_on && gnd_ok && !over) {
    v5  = clampf(vin - DROPOUT, 0.0f, 5.0f);
    v33 = clampf(v5 - DROPOUT, 0.0f, 3.3f);
  }

  float va = rail_v(sa, v5, v33), vb = rail_v(sb, v5, v33);
  bool  a_ok = rail_ok(sa, va), b_ok = rail_ok(sb, vb);

  pin_write(c->pwr_led, v5 > 2.0f ? HIGH : LOW);
  pin_write(c->rail_a, a_ok ? HIGH : LOW);
  pin_write(c->rail_b, b_ok ? HIGH : LOW);
  pin_dac_write(c->vmon, gnd_ok ? vin / VMON_DIVIDER : 0.0f);

  // Log only when something changes
  int key = (int)(vin * 10) | (sw_on << 10) | (gnd_ok << 11) | (sa << 12) | (sb << 14);
  if (key == c->last_key) return;
  c->last_key = key;

  if (!gnd_ok)      printf("[PSU] No ground from battery - check the black wire\n");
  else if (!sw_on)  printf("[PSU] Switch OFF (VIN = %.1f V)\n", vin);
  else if (over)    printf("[PSU] VIN %.1f V > 12 V - regulators would overheat! Output off\n", vin);
  else {
    printf("[PSU] VIN %.1f V | Rail A (%s): %.2f V %s | Rail B (%s): %.2f V %s\n",
           vin, sel_name(sa), va, a_ok ? "OK" : (sa ? "LOW" : ""),
                sel_name(sb), vb, b_ok ? "OK" : (sb ? "LOW" : ""));
    if (vin < 6.5f)
      printf("[PSU] Warning: VIN below 6.5 V - 5 V regulator is out of regulation\n");
  }
}

void chip_init(void) {
  chip_state_t *c = calloc(1, sizeof(chip_state_t));

  c->vin     = pin_init("VIN", ANALOG);
  c->gnd_in  = pin_init("GND_IN", INPUT_PULLUP); // reads LOW when battery "-" is wired
  c->vmon    = pin_init("VMON", ANALOG);
  c->pwr_led = pin_init("PWR_LED", OUTPUT_LOW);
  c->rail_a  = pin_init("RAIL_A", OUTPUT_LOW);
  c->rail_b  = pin_init("RAIL_B", OUTPUT_LOW);
  pin_init("GND", OUTPUT_LOW);

  c->power_attr  = attr_init("power", 1);   // 1 = ON
  c->rail_a_attr = attr_init("rail_a", 2);  // 0 = OFF, 1 = 3.3 V, 2 = 5 V
  c->rail_b_attr = attr_init("rail_b", 1);
  c->last_key    = -1;

  const timer_config_t cfg = { .callback = update, .user_data = c };
  timer_t t = timer_init(&cfg);
  timer_start(t, 100000, true); // every 100 ms

  printf("[PSU] MB102 breadboard power supply ready\n");
  update(c);
}
