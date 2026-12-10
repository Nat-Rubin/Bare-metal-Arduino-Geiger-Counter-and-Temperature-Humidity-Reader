#ifndef H_16X2_LCD_H
#define H_16X2_LCD_H

#include <stdint.h>
#include <stdbool.h>

#define LCD_init_4bMode(is8BitMode, prs, prw, pen, pdb4, pdb5, pdb6, pdb7) \
        LCD_init(is8BitMode, prs, prw, pen, 255, 255, 255, 255, pdb4, pdb5, pdb6, pdb7)


#define RS 0
#define RW 1
#define EN 2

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



/**
 * @brief Initialized 16x2 LCD
 * 
 * Sets the pins from the MCU connected to the LCD and creates the LCD struct. Does the first steps of the setup for the LCD as defined in the manual.
 * 
 * @param is8BitMode Determines if the LCD mode is 8Bit mode or 4Bit mode
 * @param prs MCU pin connected to reset pin
 * @param pro MCU pin connected to read/write pin
 * @param pen MCU pin connected to enable pin
 * @param pdb0 MCU pin connected to pin0
 * ...
 * @param pd7 Pin connected to pin7
 * 
 * @return s16x2_LCD struct
 */
s16x2_LCD LCD_init(bool is8BitMode, uint8_t prs, uint8_t prw, uint8_t pen, uint8_t pdb0, uint8_t pdb1, uint8_t pdb2, uint8_t pdb3,  uint8_t pdb4, uint8_t pdb5, uint8_t pdb6, uint8_t pdb7);

/**
 * @brief Write text to LCD.
 * 
 * Writes a given string onto LCD screen.
 * 
 * @param lcd LCD struct containing pin information.
 * @param row One of two rows for the 16x2 LCD.
 * @param col One of 16 cols for the 16x2 LCD.
 * @param str String to display.
 */
void LCD_write(s16x2_LCD *lcd, uint8_t row, uint8_t col, char *str);

/**
 * @brief Sends instruction to LCD.
 * 
 * After pins are set, this function is called to send the instruction to the LCD.
 * 
 * @param lcd s16x2_LCD struct.
 */
void sendInstruction(s16x2_LCD *lcd);

/**
 * Clears LCD display.
 */
void LCD_displayClear(s16x2_LCD *lcd);

/**
 * Moves cursor to position (0, 0).
 */
void LCD_returnHome(s16x2_LCD *lcd);

/**
 * Sets cursor direction and if thedisplay shifts.
 * 
 * @param isLeft if cursor starts on the left, moves right.
 * @param isShifted if text shifts.
 */
void LCD_entryModeSet(s16x2_LCD *lcd, bool isLeft, bool isShifted);

/**
 * @brief Display and cursor control.
 * 
 * Turns the display on or off, sets cursor visiblity and if the cursor is blinking.
 * 
 * @param isOn if display is on.
 * @param isCursor if cursor is visible.
 * @param isCursorBlinking if cursor is blinking.
 */
void LCD_displayOnOff(s16x2_LCD *lcd, bool isOn, bool isCursor, bool isCursorBlinking);

/**
 * Changes cursor position or shifts entire display.
 * 
 * @param isShiftCursorRight if shifting cursor to right, else left.
 * @param isShiftDisplayRight if shifting entire display right, else left.
 */
void LCD_cursorOrDisplayShift(s16x2_LCD *lcd, bool isShiftCursorRight, bool isShiftDisplayRight);

/**
 * Sets data length (8-bit/4-bit), number of display lines (2-line/1-line), and display font type (5x11/5x8).
 * Data length is saved in s16x2_LCD struct is8BitMode parameter.
 * 
 * @param is2LineDisplay if display is 2 lines.
 * @param hasMoreDots if 5x11, otherwise 5x8.
 */
void LCD_functionSet(s16x2_LCD *lcd, bool is2LineDisplay, bool hasMoreDots);

/**
 * 
 */
void LCD_setCGRAMAddr(s16x2_LCD *lcd, uint8_t CGRAMAddr);

/**
 * 
 */
void LCD_setDDRAMAddr(s16x2_LCD *lcd, uint8_t DDRAMAddr);
void LCD_readBusyFlagAndAddress(s16x2_LCD *lcd, uint8_t AC);
void LCD_writeDataToRAM(s16x2_LCD *lcd, uint8_t addr);


#endif