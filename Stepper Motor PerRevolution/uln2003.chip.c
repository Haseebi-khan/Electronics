// ULN2003 stepper driver board – Wokwi custom chip
//
// IN1..IN4 come from the Arduino (pins 8..11). OUT1..OUT4 drive the motor
// coils and the A-D LEDs, like on the real board.
// The board only works when it gets power on VCC (5 V from the breadboard
// power supply) and its GND is connected. With no power the motor stops,
// just like the real one when the 9V battery dies.
#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
  pin_t in[4];
  pin_t out[4];
  pin_t vcc, gnd;
  int last_powered;
} chip_state_t;

static void update(chip_state_t *c) {
  bool powered = pin_read(c->vcc) == HIGH && pin_read(c->gnd) == LOW;

  for (int i = 0; i < 4; i++) {
    pin_write(c->out[i], powered ? pin_read(c->in[i]) : LOW);
  }

  if (powered != c->last_powered) {
    c->last_powered = powered;
    if (powered) printf("[ULN2003] Powered (5V OK) - motor enabled\n");
    else printf("[ULN2003] NO POWER - check 5V/GND wires, PSU switch or battery. Motor stopped\n");
  }
}

static void on_change(void *user_data, pin_t pin, uint32_t value) {
  (void)pin; (void)value;
  update((chip_state_t *)user_data);
}

void chip_init(void) {
  chip_state_t *c = calloc(1, sizeof(chip_state_t));
  const char *in_names[4]  = { "IN1", "IN2", "IN3", "IN4" };
  const char *out_names[4] = { "OUT1", "OUT2", "OUT3", "OUT4" };

  for (int i = 0; i < 4; i++) {
    c->in[i]  = pin_init(in_names[i], INPUT_PULLDOWN);
    c->out[i] = pin_init(out_names[i], OUTPUT_LOW);
  }
  c->vcc = pin_init("VCC", INPUT_PULLDOWN); // LOW when nothing is connected
  c->gnd = pin_init("GND", INPUT_PULLUP);   // HIGH when ground is missing
  c->last_powered = -1;

  const pin_watch_config_t watch = { .user_data = c, .edge = BOTH, .pin_change = on_change };
  for (int i = 0; i < 4; i++) pin_watch(c->in[i], &watch);
  pin_watch(c->vcc, &watch);
  pin_watch(c->gnd, &watch);

  update(c);
}
