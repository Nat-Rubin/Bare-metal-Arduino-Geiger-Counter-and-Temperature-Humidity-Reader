#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "externalInterrupt.h"

void externalInterrupt_init(uint8_t n) {
    switch (n) {
        case 2:
            EICRA |= _BV(ISC01);
            EIMSK |= _BV(INT0);
            break;
        case 3:
            EICRA |= _BV(ISC11);
            EIMSK |= _BV(INT1);

            break;
    }
}