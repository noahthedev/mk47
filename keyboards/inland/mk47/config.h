// Copyright 2024 QMK Contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// -----------------------------------------------------------------------------
// I2C — SNLED27351 RGB LED driver (I2C1, Fast Mode 400 kHz)
// -----------------------------------------------------------------------------
#define I2C1_OPMODE      OPMODE_I2C
#define I2C1_CLOCK_SPEED 400000

// SNLED27351 I2C address — ADDR pin tied to GND on MK47 hardware
#define SNLED27351_I2C_ADDRESS_1 SNLED27351_I2C_ADDRESS_GND

// -----------------------------------------------------------------------------
// SPI / QSPI Flash — wear-leveling EEPROM backing store
// Peripheral: WB32 QSPI  Pins: SCK=B3, MOSI=B5, MISO=B4, CS=C12
// -----------------------------------------------------------------------------
#define SPI_DRIVER            SPIDQ
#define SPI_SCK_PIN           B3
#define SPI_SCK_PAL_MODE      5
#define SPI_MOSI_PIN          B5
#define SPI_MOSI_PAL_MODE     5
#define SPI_MISO_PIN          B4
#define SPI_MISO_PAL_MODE     5
#define EXTERNAL_FLASH_SPI_SLAVE_SELECT_PIN C12

// Wear-leveling backing store size (8 KB)
#define WEAR_LEVELING_BACKING_SIZE (8 * 1024)
