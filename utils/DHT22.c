#include <stdint.h>
#include <stdbool.h>
#include <avr/io.h>

#define CLOCK_SPEED 16000

static uint8_t pinRead(uint8_t pin) {
    if (pin <= 7) return (PIND >> pin) & 1;
    else if (pin <= 13) return (PINB >> (pin - 8)) & 1;
    return 0;
}

uint32_t expectPulse(uint8_t pin, uint32_t delay) {
    bool level = pinRead(pin);
    cli();
    uint32_t count = 0;
    while (pinRead(pin) == level) {
        if (count++ >= maxcycles) {
            sei();
            return UINT32_MAX;
        }
    }
    sei();
}

void DHT22_init(uint8_t pin) {
    /*
        Host sends start signal - 1ms
        Host pulls up and waits for sensor's response - 20-40us
        Sensor sends response - 80us
        Sensor pulls up, gets ready to output signal - 80us
        Sensor outputs 0s and 1s
            - each bit transmission starts with low-level that lasts 50us
            - following signal length determines bit value
                - 26-28us: 0
                - 70us: 1
        Sensor pulls low
        RL pulls up, transmission ends
    */

    

}