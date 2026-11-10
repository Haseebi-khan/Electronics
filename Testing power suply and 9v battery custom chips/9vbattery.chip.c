#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  pin_t vcc_pin;
  pin_t gnd_pin;
} chip_state_t;

void chip_init() {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  if (!chip) {
    fprintf(stderr, "Failed to allocate memory\n");
    return;
  }

  chip->vcc_pin = pin_init("VCC", OUTPUT);
  chip->gnd_pin = pin_init("GND", OUTPUT);

  pin_write(chip->vcc_pin, HIGH); // Simulate VCC (5V digital)
  pin_write(chip->gnd_pin, LOW);  // GND

  printf("🔋 Simulated 5V Power: VCC = HIGH, GND = LOW\n");
}

void chip_destroy(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  if (chip) {
    free(chip);
  }
}
