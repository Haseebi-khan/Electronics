#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  pin_t power_pin;        // Digital output for powering LED (acts like VCC)
  pin_t gnd_pin;          // GND
  timer_t loop_timer;     // Periodic voltage check
  uint32_t voltage_attr;  // Slider attribute
} chip_state_t;

void update_output(chip_state_t *chip) {
  int voltage = attr_read(chip->voltage_attr);

  if (voltage < 1) voltage = 1;
  if (voltage > 25) voltage = 25;

  // Power pin is HIGH if voltage >= 2V (enough to light LED)
  if (voltage >= 2) {
    pin_write(chip->power_pin, HIGH);  // Power ON
  } else {
    pin_write(chip->power_pin, LOW);   // Power OFF
  }

  pin_write(chip->gnd_pin, LOW); // GND stays LOW

  printf("⚡ Power Supply Voltage: %dV → Pin is %s\n",
         voltage, (voltage >= 2 ? "HIGH (ON)" : "LOW (OFF)"));
}

void loop_callback(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  update_output(chip);
}

void chip_init() {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  if (!chip) {
    fprintf(stderr, "Failed to allocate memory for chip\n");
    return;
  }

  chip->power_pin = pin_init("VCC", OUTPUT);
  chip->gnd_pin   = pin_init("GND", OUTPUT);

  chip->voltage_attr = attr_init("voltage", 9); // Default to 9V

  // Set up repeating timer
  timer_config_t config = {
    .callback = loop_callback,
    .user_data = chip,
  };
  chip->loop_timer = timer_init(&config);
  timer_start(chip->loop_timer, 500000, true);  // every 0.5s

  printf("🔌 Adjustable Power Supply (LED-compatible) Initialized\n");
  update_output(chip);
}

void chip_destroy(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  if (chip) {
    timer_stop(chip->loop_timer);
    free(chip);
  }
}
