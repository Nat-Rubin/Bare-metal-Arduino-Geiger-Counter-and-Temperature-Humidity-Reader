#ifndef H_16X2_LCD_H
#define H_16X2_LCD_H

#include <stdint.h>
#include <stdbool.h>

#define LCD_init_4bMode(is8BitMode, prs, prw, pen, pdb4, pdb5, pdb6, pdb7) \
        LCD_init(is8BitMode, prs, prw, pen, 255, 255, 255, 255, pdb4, pdb5, pdb6, pdb7)

// #define VSS 0  // ground
// #define VDD 1  // +5.0V
// #define VO 2   // contrast display with potentiometer
#define RS 0
#define RW 1
#define EN 2
// #define A 6    // Backlight Anode
// #define K 7    // Backlite Cathode

#define DB0 0
#define DB1 1
#define DB2 2
#define DB3 3
#define DB4 4
#define DB5 5
#define DB6 6
#define DB7 7


typedef struct {
    uint8_t functionPins;
    uint8_t dataPins;
    uint8_t processorPins[11];
    bool is8BitMode;
} s16x2_LCD;


void LCD_write(s16x2_LCD *lcd, uint8_t row, uint8_t col, char *str);
s16x2_LCD LCD_init(bool is8BitMode, uint8_t prs, uint8_t prw, uint8_t pen, uint8_t pdb0, uint8_t pdb1, uint8_t pdb2, uint8_t pdb3,  uint8_t pdb4, uint8_t pdb5, uint8_t pdb6, uint8_t pdb7);
void sendInstruction(s16x2_LCD *lcd);
void LCD_displayClear(s16x2_LCD *lcd);
void LCD_returnHome(s16x2_LCD *lcd);
void LCD_entryModeSet(s16x2_LCD *lcd, bool isLeft, bool isShifted);
void LCD_displayOnOff(s16x2_LCD *lcd, bool isOn, bool isCursor, bool isCursorBlinking);
void LCD_cursorOrDisplayShift(s16x2_LCD *lcd, bool isSetCursor, bool isLeft);
void LCD_functionSet(s16x2_LCD *lcd, bool is2LineDisplay, bool hasMoreDots);
void LCD_setCGRAMAddr(s16x2_LCD *lcd, uint8_t CGRAMAddr);
void LCD_setDDRAMAddr(s16x2_LCD *lcd, uint8_t DDRAMAddr);
void LCD_readBusyFlagAndAddress(s16x2_LCD *lcd, uint8_t AC);
void LCD_writeDataToRAM(s16x2_LCD *lcd, uint8_t addr);


#endif