#ifndef UART_H
#define UART_H

#include <stdint.h>

/**
 * Initializes Serial Monitor.
 * 
 * @param baud Baud rate.
 */
void UART_init(uint32_t baud);

/**
 * Sends one byte of information to the Serial Monitor.
 */
void UART_sendByte(uint8_t data);

/**
 * Prints a string onto the Serial Monitor.
 */
void printString(const char* str);

/**
 * Prints an int onto the Serial Monitor.
 */
void printInt(uint32_t n);

/**
 * Prints an int onto the Serial Monitor and a new line.
 */
void printIntln(uint32_t n);

/**
 * Prints a float onto the Serial Monitor and a new line.
 */
void printFloatln(float n);

#endif