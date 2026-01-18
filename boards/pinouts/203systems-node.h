#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

// Default I2C
static const uint8_t SDA = 47;
static const uint8_t SCL = 48;

// Default SPI (shared with SD)
static const uint8_t SS = 14;   // PIN_SD_D3 / SDCARD_CS
static const uint8_t MOSI = 12; // PIN_SD_CMD
static const uint8_t MISO = 11; // PIN_SD_D0
static const uint8_t SCK = 16;  // PIN_SD_CLK

#endif /* Pins_Arduino_h */
