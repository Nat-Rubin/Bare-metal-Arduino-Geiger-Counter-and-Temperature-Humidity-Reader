#ifndef DHT22_H
#define DHT22_H

#include <stdint.h>

typedef struct {
    float humidity;
    float temp;
} sDHT22;

/**
 * Sets digital pin mode to input or output.
 * 
 * @param pin 0-13.
 * @param mode if output, else input.
 */
static void pinModeSet(uint8_t pin, bool mode);

/**
 * Sets pin to high or low, or enables pull-up resistor.
 * 
 * @param pin 0-13,
 * @param level any value > 0 if high or pull-up resistor enabled, else low.
 */
static void pinWrite(uint8_t pin, uint8_t level);

/**
 * Reads pin value.
 * 
 * @return 1 if pin is high, else 0.
 */
static inline uint8_t pinRead(uint8_t pin);

/**
 * Reads the pulse from the DHT22 with a max delay acting as a timeout.
 * 
 * @param pin Pin connected to DHT22.
 * 
 * @return Returns a count equivalent to the pulse length in us.
 */
static uint32_t readPulse(uint8_t pin, uint32_t maxDelayUs);

/**
 * Initialized DHT22. Pretty much just sets the pin.
 * 
 * @param _pin MCU pin connected to the DHT22.
 */
void DHT22_init(uint8_t _pin);

/**
 * Retrieves relative humidity and temperature in c.
 * 
 * @return sDHT22 struct {humidity, temperature}.
 */
sDHT22 DHT22_getData();


#endif