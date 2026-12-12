// VL53L0X Time-of-Flight sensor model for Wokwi (I2C address 0x29).
//
// Models the register interface that the Pololu "VL53L0X" Arduino library uses:
//  - model ID 0xEE at 0xC0, paged register file selected by 0xFF
//  - reference-SPAD info handshake (0x83 / 0x92)
//  - single-shot (SYSRANGE_START=0x01), back-to-back (0x02) and timed (0x04) ranging
//  - RESULT_INTERRUPT_STATUS (0x13) ready bits, range in 0x1E/0x1F, interrupt clear (0x0B)
//  - GPIO1 interrupt output (active low, as configured by the library)
//  - XSHUT: pulled up on the breakout; holding it low shuts the sensor down
// Physical behaviour: ~33 ms per measurement (default timing budget), range noise of
// about +/-(1 mm + 1.5 %), and no target beyond 2000 mm returns 8190 like the real part.
//
// SPDX-License-Identifier: MIT

#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define I2C_ADDR 0x29

#define REG_SYSRANGE_START          0x00
#define REG_SYSTEM_INTERRUPT_CLEAR  0x0B
#define REG_RESULT_INTERRUPT_STATUS 0x13
#define REG_RESULT_RANGE_STATUS     0x14
#define REG_MODEL_ID                0xC0
#define REG_PAGE_SELECT             0xFF

#define MEASURE_US      33000   // default timing budget ~33 ms
#define MAX_RANGE_MM    2000
#define OUT_OF_RANGE_MM 8190

typedef struct {
  pin_t gpio1;
  pin_t xshut;
  uint32_t distance_attr;
  uint32_t noise_attr;
  timer_t timer;

  uint8_t regs[8][256];  // page = value of 0xFF (masked to 3 bits)
  uint8_t page;
  uint8_t reg;           // current register pointer
  bool first_byte;       // next written byte is the register address
  bool continuous;
  bool data_ready;
  uint32_t rng;
} chip_state_t;

static uint8_t *reg_ptr(chip_state_t *c, uint8_t reg) {
  if (reg == REG_PAGE_SELECT) return &c->page;
  return &c->regs[c->page & 7][reg];
}

static void set_gpio1(chip_state_t *c) {
  // Library configures GPIO1 active low "new sample ready".
  pin_write(c->gpio1, c->data_ready ? LOW : HIGH);
}

static float noise_mm(chip_state_t *c, float mm) {
  // Sum of 4 uniform samples ~ Gaussian, sigma ~ (1 mm + 1.5 %)/2
  float s = 0;
  for (int i = 0; i < 4; i++) {
    c->rng = c->rng * 1103515245u + 12345u;
    s += ((c->rng >> 16) & 0x7FFF) / 32767.0f - 0.5f;
  }
  return s * (1.0f + mm * 0.015f);
}

static void measurement_done(void *user_data) {
  chip_state_t *c = user_data;
  float mm = (float)attr_read(c->distance_attr);
  uint16_t range;
  uint8_t status;
  if (mm > MAX_RANGE_MM) {
    range = OUT_OF_RANGE_MM;
    status = (4 << 3);         // phase fail / no target
  } else {
    if (attr_read(c->noise_attr)) mm += noise_mm(c, mm);
    if (mm < 0) mm = 0;
    range = (uint16_t)(mm + 0.5f);
    status = (11 << 3);        // range valid
  }
  c->regs[0][REG_RESULT_RANGE_STATUS] = status;
  c->regs[0][REG_RESULT_RANGE_STATUS + 10] = range >> 8;
  c->regs[0][REG_RESULT_RANGE_STATUS + 11] = range & 0xFF;
  c->regs[0][REG_SYSRANGE_START] &= ~0x01;
  c->data_ready = true;
  set_gpio1(c);
  if (c->continuous) timer_start(c->timer, MEASURE_US, false);
}

static void start_ranging(chip_state_t *c, uint8_t value) {
  if (value & 0x02 || value & 0x04) {
    c->continuous = true;
    timer_start(c->timer, MEASURE_US, false);
  } else if (value & 0x01) {
    c->continuous = false;
    timer_start(c->timer, MEASURE_US, false);
  } else {
    // 0x00 (or stop): halt continuous ranging
    c->continuous = false;
    timer_stop(c->timer);
  }
}

static uint8_t read_reg(chip_state_t *c, uint8_t reg) {
  if (c->page == 0) {
    if (reg == REG_RESULT_INTERRUPT_STATUS) return c->data_ready ? 0x07 : 0x00;
    if (reg == REG_SYSRANGE_START) return c->regs[0][reg] & ~0x01;  // start bit clears at once
  }
  if (reg == 0x83 && c->regs[c->page & 7][0x83] == 0x00) return 0x10;  // SPAD info ready
  return *reg_ptr(c, reg);
}

static void write_reg(chip_state_t *c, uint8_t reg, uint8_t value) {
  *reg_ptr(c, reg) = value;
  if (c->page != 0) return;
  if (reg == REG_SYSRANGE_START) start_ranging(c, value);
  if (reg == REG_SYSTEM_INTERRUPT_CLEAR && (value & 0x01)) {
    c->data_ready = false;
    set_gpio1(c);
  }
}

static bool on_connect(void *user_data, uint32_t address, bool read) {
  chip_state_t *c = user_data;
  if (pin_read(c->xshut) == LOW) return false;  // in shutdown: NACK
  if (!read) c->first_byte = true;
  return true;
}

static uint8_t on_read(void *user_data) {
  chip_state_t *c = user_data;
  return read_reg(c, c->reg++);
}

static bool on_write(void *user_data, uint8_t data) {
  chip_state_t *c = user_data;
  if (c->first_byte) {
    c->reg = data;
    c->first_byte = false;
  } else {
    write_reg(c, c->reg++, data);
  }
  return true;
}

static void on_disconnect(void *user_data) {}

static void reset_regs(chip_state_t *c) {
  memset(c->regs, 0, sizeof(c->regs));
  c->page = 0;
  c->regs[0][REG_MODEL_ID] = 0xEE;   // IDENTIFICATION_MODEL_ID
  c->regs[0][0xC1] = 0xAA;
  c->regs[0][0xC2] = 0x10;           // revision
  c->regs[0][0x91] = 0x3C;           // stop variable
  c->regs[0][0x89] = 0x00;           // VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV (2V8 mode bit set by lib)
  c->regs[0][0x84] = 0x01;           // GPIO_HV_MUX_ACTIVE_HIGH
  c->regs[0][0xF8] = 0x00;           // OSC_CALIBRATE_VAL hi
  c->regs[0][0xF9] = 0x00;
  for (int i = 0; i < 6; i++) c->regs[0][0xB0 + i] = 0xFF;  // ref SPAD enables
  // SPAD info (read on page 7 during getSpadInfo): 5 aperture SPADs
  for (int p = 0; p < 8; p++) c->regs[p][0x92] = 0x85;
  c->data_ready = false;
  c->continuous = false;
}

static void on_xshut(void *user_data, pin_t pin, uint32_t value) {
  chip_state_t *c = user_data;
  if (value == LOW) {
    timer_stop(c->timer);
    reset_regs(c);
    set_gpio1(c);
  }
}

void chip_init(void) {
  chip_state_t *c = calloc(1, sizeof(chip_state_t));
  c->rng = 0x12345678;
  c->distance_attr = attr_init("distance", 58);
  c->noise_attr = attr_init("noise", 1);
  c->gpio1 = pin_init("GPIO1", OUTPUT_HIGH);
  c->xshut = pin_init("XSHUT", INPUT_PULLUP);
  reset_regs(c);

  const timer_config_t timer_cfg = { .user_data = c, .callback = measurement_done };
  c->timer = timer_init(&timer_cfg);

  const pin_watch_config_t watch = { .user_data = c, .edge = FALLING, .pin_change = on_xshut };
  pin_watch(c->xshut, &watch);

  const i2c_config_t i2c = {
    .user_data = c,
    .address = I2C_ADDR,
    .scl = pin_init("SCL", INPUT),
    .sda = pin_init("SDA", INPUT),
    .connect = on_connect,
    .read = on_read,
    .write = on_write,
    .disconnect = on_disconnect,
  };
  i2c_init(&i2c);

  printf("VL53L0X ready at 0x%02X\n", I2C_ADDR);
}