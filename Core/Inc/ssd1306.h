#pragma once

#include "stm32l4xx_hal.h"
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// I2C address for the SSD1306 module is 0x3C (7 bit). Some modules are 0x3D.
#define SSD1306_I2C_ADDR_A (0x3C)
#define SSD1306_I2C_ADDR_B (0x3D)

// Our module:
#define SSD1306_I2C_ADDR   SSD1306_I2C_ADDR_A


#define SSD1306_WIDTH  128u
#define SSD1306_HEIGHT 64u
#define SSD1306_PAGES  (SSD1306_HEIGHT / 8u)
#define SSD1306_BUF_SZ (SSD1306_WIDTH * SSD1306_PAGES)

// Simple 5x7 font (ASCII 32..127)
typedef struct {
  uint8_t width;
  uint8_t height;
  const uint8_t *data; // packed columns
} FontDef;

extern const FontDef Font_5x7;

HAL_StatusTypeDef SSD1306_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef SSD1306_UpdateScreen(void);
void             SSD1306_Fill(uint8_t color); // 0=black, 1=white
void             SSD1306_SetCursor(uint8_t x, uint8_t y); // y in pixels
char             SSD1306_WriteChar(char ch, const FontDef *font, uint8_t color);
char             SSD1306_WriteString(const char *str, const FontDef *font, uint8_t color);

// probe address to confirm 0x3C vs 0x3D
HAL_StatusTypeDef SSD1306_Probe(I2C_HandleTypeDef *hi2c);

#ifdef __cplusplus
}
#endif
