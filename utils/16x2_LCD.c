// TODO: fix to use pull-up resistors in arduino
// TODO: fix timing constraints for r/w
// TODO: change to work with all lcd displays, not just 16x2. Should be able to change the offsets

#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <avr/io.h>
#include <util/delay.h>
#include "16x2_LCD.h"
#include "UART.h"


static void pinModeOut(uint8_t pin) {
    if (pin <= 7)       DDRD |= _BV(pin);
    else if (pin <= 13) DDRB |= _BV(pin-8);
}

static void pinWrite(uint8_t pin, uint8_t level) {
    if (pin <= 7) {
        if (level)  PORTD |= _BV(pin);
        else        PORTD &= ~_BV(pin);
    } else if (pin <= 13) {
        if (level)  PORTB |= _BV(pin-8);
        else        PORTB &= ~_BV(pin-8);
    }
}

static void pulseEn(s16x2_LCD *lcd) {
    uint8_t en = lcd->processorPins[EN];
    pinWrite(en, 0);
    _delay_us(1);
    pinWrite(en, 1);
    _delay_us(1);
    pinWrite(en, 0);
    _delay_us(50);
}

static void writeNibble(s16x2_LCD *lcd, uint8_t nibble) {
    pinWrite(lcd->processorPins[0], 0);
    pinWrite(lcd->processorPins[1], 0);
    for (uint8_t i = 0; i < 4; i++) {
        pinWrite(lcd->processorPins[7+i], (nibble >> i) & 1);
    }
    pulseEn(lcd);
}

/*
 * VSS set to GND
 * VDD set to +5V power supply
 * VO contrast tied to potentiometer
 * A backlight anonde, set to 1 (+5V)
 * K backlight cathode, set to 0 (GND)
 * prw can be set to ground if only writing to LCD
 * Any pin that is unused or set to ground should be set to a value greater than 13, reccommended 255 (uint8_t max)
 */

s16x2_LCD LCD_init(bool is8BitMode,
    uint8_t prs, uint8_t prw, uint8_t pen, uint8_t pdb0, uint8_t pdb1, uint8_t pdb2,
    uint8_t pdb3, uint8_t pdb4, uint8_t pdb5, uint8_t pdb6, uint8_t pdb7) {
        
    s16x2_LCD lcd = {
        .functionPins = 0,
        .dataPins = 0,
        .processorPins = {prs, prw, pen, pdb0, pdb1, pdb2, pdb3, pdb4, pdb5, pdb6, pdb7},
        .is8BitMode = is8BitMode,
    };

    for (uint8_t i = 0; i < 11; i++) {
        pinModeOut(lcd.processorPins[i]);
        pinWrite(lcd.processorPins[i], 0);
    }

    // initialization
    if (is8BitMode) {
        LCD_functionSet(&lcd, true, false);         _delay_us(45);
        LCD_functionSet(&lcd, true, false);         _delay_us(45);
    } else {
        writeNibble(&lcd, 0b0011); _delay_us(45);
        writeNibble(&lcd, 0b0011); _delay_us(45);
        writeNibble(&lcd, 0b0011); _delay_us(45);
        writeNibble(&lcd, 0b0010); _delay_us(45);
    }
    LCD_functionSet(&lcd, true, false);         _delay_us(40);
    LCD_displayOnOff(&lcd, true, false, false); _delay_us(40);
    LCD_displayClear(&lcd); _delay_ms(1600);
    LCD_entryModeSet(&lcd, true, false);

    return lcd;
}

// TODO: add wrapping for large strings
void LCD_write(s16x2_LCD *lcd, uint8_t row, uint8_t col, char *str) {
    int addr = (0x40*row)+col;
    LCD_setDDRAMAddr(lcd, addr);
    while (*str) {
        LCD_writeDataToRAM(lcd, (uint8_t)*str++);
    }
}

void LCD_displayClear(s16x2_LCD *lcd) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB0);
    sendInstruction(lcd);
    _delay_ms(2);
}

void LCD_returnHome(s16x2_LCD *lcd) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB1);
    sendInstruction(lcd);
    _delay_ms(2);
}

/**
 * isLeft !isShifted, 0000 0110: cursor moves right
 * !isLeft !isShifted, 0000 0100: cursor moves left
 * isLeft isShifted, 0000 0111: text shifts left
 * !isLeft isShifted, 0000 0101: text shifts right
 */
void LCD_entryModeSet(s16x2_LCD *lcd, bool isLeft, bool isShifted) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB2);
    if (isLeft)   lcd->dataPins |= (1<<DB1);
    if (isShifted)  lcd->dataPins |= (1<<DB0);
    sendInstruction(lcd);
}

void LCD_displayOnOff(s16x2_LCD *lcd, bool isOn, bool isCursor, bool isCursorBlinking) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB3);
    if (isOn)               lcd->dataPins |= (1<<DB2);
    if (isCursor)           lcd->dataPins |= (1<<DB1);
    if (isCursorBlinking)   lcd->dataPins |= (1<<DB0);
    sendInstruction(lcd);
}

void LCD_cursorOrDisplayShift(s16x2_LCD *lcd, bool isShiftCursorRight, bool isShiftDisplayRight) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB4);
    if (isShiftCursorRight)    lcd->dataPins |= (1<<DB3);
    if (isShiftDisplayRight)         lcd->dataPins |= (1<<DB2);
    sendInstruction(lcd);
}

void LCD_functionSet(s16x2_LCD *lcd, bool is2LineDisplay, bool hasMoreDots) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB5);
    if (lcd->is8BitMode)     lcd->dataPins |= (1<<DB4);
    if (is2LineDisplay) lcd->dataPins |= (1<<DB3);
    if (hasMoreDots)    lcd->dataPins |= (1<<DB2);
    sendInstruction(lcd);
}

/**
 * TODO: make sure it works and test
 */
void LCD_setCGRAMAddr(s16x2_LCD *lcd, uint8_t CGRAMAddr) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB6);
    
    assert(CGRAMAddr <= 0b00111111);
    
    lcd->dataPins |= (((CGRAMAddr >> DB5) & 1) << DB5);
    lcd->dataPins |= (((CGRAMAddr >> DB4) & 1) << DB4);
    lcd->dataPins |= (((CGRAMAddr >> DB3) & 1) << DB3);
    lcd->dataPins |= (((CGRAMAddr >> DB2) & 1) << DB2);
    lcd->dataPins |= (((CGRAMAddr >> DB1) & 1) << DB1);
    lcd->dataPins |= (((CGRAMAddr >> DB0) & 1) << DB0);
    sendInstruction(lcd);
}

/**
 * TODO: make sure it works and test
 */
void LCD_setDDRAMAddr(s16x2_LCD *lcd, uint8_t DDRAMAddr) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = 0;
    lcd->dataPins |= (1<<DB7);

    assert(DDRAMAddr <= 0b01111111);
    
    lcd->dataPins |= (((DDRAMAddr >> DB6) & 1) << DB6);
    lcd->dataPins |= (((DDRAMAddr >> DB5) & 1) << DB5);
    lcd->dataPins |= (((DDRAMAddr >> DB4) & 1) << DB4);
    lcd->dataPins |= (((DDRAMAddr >> DB3) & 1) << DB3);
    lcd->dataPins |= (((DDRAMAddr >> DB2) & 1) << DB2);
    lcd->dataPins |= (((DDRAMAddr >> DB1) & 1) << DB1);
    lcd->dataPins |= (((DDRAMAddr >> DB0) & 1) << DB0);
    sendInstruction(lcd);
}

/**
 * TODO: implement
*/
void LCD_readBusyFlagAndAddress(s16x2_LCD *lcd, uint8_t AC) {
    lcd->functionPins &= ~(1<<RS);
    lcd->functionPins |= (1<<RW);
    
    /* ... */
}

void LCD_writeDataToRAM(s16x2_LCD *lcd, uint8_t data) {
    lcd->functionPins |= (1<<RS);
    lcd->functionPins &= ~(1<<RW);
    lcd->dataPins = data;
    sendInstruction(lcd);
}

uint8_t LCD_readDataFromRAM(s16x2_LCD *lcd, uint8_t data) {
    lcd->functionPins |= (1<<RS) | (1<<RW);
    lcd->dataPins = data;
    sendInstruction(lcd);
}

// TODO: implement 4bit mode (upper bits first, shift lower bits to upper bits)
// processorPins[0] = rs, processorPins[1] = rw, processorPins[2] = pen, needs to match with LCD_init;
static void sendInstruction(s16x2_LCD *lcd) {
    pinWrite(lcd->processorPins[0], (lcd->functionPins >> RS) & 1);
    pinWrite(lcd->processorPins[1], (lcd->functionPins >> RW) & 1);

    if (lcd->is8BitMode) {
        for (uint8_t i = 0; i < 8; i++) {
            pinWrite(lcd->processorPins[3+i], (lcd->dataPins >> i) & 1);
        }
        pulseEn(lcd);
    } else {
        for (uint8_t i = 4; i < 8; i++) {
            pinWrite(lcd->processorPins[3+i], (lcd->dataPins >> i) & 1);
        }
        pulseEn(lcd);
        for (uint8_t i = 4; i < 8; i++) {
            pinWrite(lcd->processorPins[3+i], (lcd->dataPins >> i-4) & 1);
        }
        pulseEn(lcd);
    }
}
