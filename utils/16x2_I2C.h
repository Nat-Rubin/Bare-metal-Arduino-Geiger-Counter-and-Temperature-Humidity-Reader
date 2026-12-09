#ifndef H_16X2_I2C_H
#define H_16X2_I2C_H

#include <stdint.h>
#include <stdbool.h>

void LCD_I2C_init(uint8_t sda, uint8_t scl, bool is8BitMode);


#endif