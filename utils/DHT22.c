#include <stdint.h>
#include <stdbool.h>
#include <stdint.h>
#include <float.h>
#include <avr/io.h>
#include <util/atomic.h>
#include <util/delay.h>

#include "DHT22.h"
#include "UART.h"

uint8_t pin;

static void pinModeSet(uint8_t pin, bool mode) {
    if (pin <= 7)
        if (mode)       DDRD |= _BV(pin);
        else            DDRD &= ~_BV(pin);
    else if (pin <= 13) 
        if (mode)       DDRB |= _BV(pin-8);
        else            DDRB &= ~_BV(pin-8);
}

/**
 * If pin mode is high and level is high, pin is set to high.
 * If pin mode is high and level is low, pin is set to low.
 * If pin mode is low and level is high, pull-up resistor is enabled.
 * If pin mode is low and level is low, pin is input without pull-up resistor
 */
static void pinWrite(uint8_t pin, uint8_t level) {
    if (pin <= 7) {
        if (level)  PORTD |= _BV(pin);
        else        PORTD &= ~_BV(pin);
    } else if (pin <= 13) {
        if (level)  PORTB |= _BV(pin-8);
        else        PORTB &= ~_BV(pin-8);
    }
}

static inline uint8_t pinRead(uint8_t pin) {
    if (pin <= 7) return (PIND >> pin) & 1;
    else if (pin <= 13) return (PINB >> (pin - 8)) & 1;
    return 0;
}

static uint32_t readPulse(uint8_t pin, uint32_t maxDelayUs) {
    uint32_t maxCycles = ((F_CPU / 1000000UL) * (maxDelayUs)) / 16UL;
    bool level = pinRead(pin);
    uint32_t count = 0;
    
    while (pinRead(pin) == level) {
        if (count++ >= maxCycles) {
            return 0;
        }
    }
    return count;
}

void DHT22_init(uint8_t _pin) {
   
    pin = _pin;
    
}

/**
 * Host sends start signal - 1ms
 * Host pulls up and waits for sensor's response - 20-40us
 * Sensor sends response - 80us
 * Sensor pulls up, gets ready to output signal - 80us
 * Sensor outputs 0s and 1s
 *     - each bit transmission starts with low-level that lasts 50us
 *     - following signal length determines bit value
 *         - 26-28us: 0
 *         - 70us: 1
 * Sensor pulls low
 * RL pulls up, transmission ends
 */
sDHT22 DHT22_getData() {
    sDHT22 error = {FLT_MAX, FLT_MAX};
    uint8_t data[5] = {0};
    bool success;

    pinModeSet(pin, 1);
    pinWrite(pin, 0);
    _delay_us(1100);

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        pinModeSet(pin, 0);
        pinWrite(pin, 1);
        _delay_us(55);

        success =   readPulse(pin, 150) != 0 &&
                    readPulse(pin, 150) != 0;

        for (int i = 0; success && i < 40; i++) {
            uint32_t low = readPulse(pin, 100);
            if (!low) {
                success = false;
                printIntln((uint32_t)success);
                break;
            }
            uint32_t high = readPulse(pin, 150);
            if (!high) {
                printIntln((uint32_t)success);
                success = false;
                break;
            }
            uint8_t bit = (high > low);
            data[i/8] = (uint8_t)((data[i/8] << 1) | bit);
        }

        if (!success) return error;
        
        uint8_t sum = data[0] + data[1] + data[2] + data[3];
        if (sum != data[4]) return error;
        
        uint16_t rawH = ((uint16_t)data[0] << 8) | data[1];
        uint16_t rawT = ((uint16_t)data[2] << 8) | data[3];

        float temp = (rawT & 0x7FFF) / 10.0f;
        if (rawT & 0x8000) temp = -temp;

        return (sDHT22){rawH/10.0f, temp};
    }
}