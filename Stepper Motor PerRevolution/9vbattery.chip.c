// 9V Battery – Wokwi custom chip
// Outputs the battery voltage as an ANALOG level on VBAT (use the slider to
// simulate a fresh 9.6 V battery draining down to empty).
#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define VBAT_MAX 9.6f

typedef struct {
  pin_t vbat;
  pin_t gnd;
  uint32_t voltage_attr;
  float last_v;
} chip_state_t;

static const char *battery_status(float v) {
  if (v >= 8.4f) return "fresh";
  if (v >= 7.0f) return "OK";
  if (v >= 6.5f) return "LOW - replace soon";
  return "DEAD - 5V rail will drop out";
}

static void update(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  float v = attr_read_float(chip->voltage_attr);
  if (v < 0.0f) v = 0.0f;
  if (v > VBAT_MAX) v = VBAT_MAX;

  pin_dac_write(chip->vbat, v);

  float diff = v - chip->last_v;
  if (diff > 0.05f || diff < -0.05f) {
    printf("[9V battery] %.1f V (%s)\n", v, battery_status(v));
    chip->last_v = v;
  }
}

void chip_init(void) {
  chip_state_t *chip = calloc(1, sizeof(chip_state_t));
  chip->vbat = pin_init("VBAT", ANALOG);
  chip->gnd = pin_init("GND", OUTPUT_LOW);
  chip->voltage_attr = attr_init_float("voltage", 9.0f);
  chip->last_v = -1.0f;

  const timer_config_t cfg = { .callback = update, .user_data = chip };
  timer_t t = timer_init(&cfg);
  timer_start(t, 100000, true); // re-read slider every 100 ms

  update(chip);
}
