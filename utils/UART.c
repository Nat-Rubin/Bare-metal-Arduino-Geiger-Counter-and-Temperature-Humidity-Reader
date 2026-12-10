#include <stdint.h>
#include <stdio.h>
#include <avr/io.h>
#include "UART.h"

void UART_init(uint32_t baud ) {
    uint16_t ubbr_val = (F_CPU/(16UL * baud))-1;
    UBRR0H = (uint8_t)(ubbr_val >> 8);
    UBRR0L = (uint8_t)(ubbr_val);
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_sendByte(uint8_t data) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

void printString(const char* str) {
    while (*str) {
        UART_sendByte(*str++);
    }
}

void printInt(uint32_t n) {
    char buffer[13];
    snprintf(buffer, sizeof(buffer), "%lu", n);
    printString(buffer);
}

void printIntln(uint32_t n) {
    char buffer[13];
    snprintf(buffer, sizeof(buffer), "%lu\n", n);
    printString(buffer);
}

void printFloatln(float n) {
    char buffer[24];
    snprintf(buffer, sizeof(buffer), "%.4f\n", n);
    printString(buffer);
}