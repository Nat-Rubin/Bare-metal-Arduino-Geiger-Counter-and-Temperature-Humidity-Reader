#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

#include "sysTime.h"

static volatile uint32_t msCounter = 0;
static volatile uint32_t usCounter = 0;

void sysTimeUs_init() {
    TCCR1A &= ~(_BV(WGM11) | _BV(WGM10));
    TCCR1B |= _BV(WGM12);
    TCCR1B &= ~_BV(WGM13);

    TCCR1B |= _BV(CS10);
    TCCR1B &= ~(_BV(CS12) | _BV(CS11));

    OCR1A = 15;

    TIMSK1 |= _BV(OCIE1A);
}

void sysTime_init() {
    // 1. Waveform settings
    // millis() -> normal mode, counting direction always up and no counter clear is performed, max 8b val
    // each sec = 1024ms, not exact 1sec

    // CTC mode : 249 (can init val)
    // sysTime -> 0 - 249 gives 250, 250 * 4 = 1000ms (1s)
    
    // Ticks by default at 16MHz
    // 16M / 64 = 250K ticks/sec / 1000ms = 250 ticks/ms

    // Waveform generation mode
    TCCR0A |= _BV(WGM01);
    TCCR0A &= ~_BV(WGM00);
    TCCR0B &= ~_BV(WGM02);

    // 2. Prescalers

    TCCR0B |= _BV(CS01);
    TCCR0B |= _BV(CS00);
    TCCR0B &= ~_BV(CS02);
    
    // 3. Calling Interrupts
    OCR0A = 249;  // overflow flag (0 - 249)

    TIMSK0 |= _BV(OCIE0A);  // enable interrupt

}

ISR(TIMER0_COMPA_vect) {
    msCounter++;
}

ISR(TIMER1_COMPA_vect) {
    usCounter++;
}

/**
 * get time as ms
 */
uint32_t sysTime(void) {
    uint32_t time;
    cli(); // stop interrupts
    time = msCounter;
    sei(); // start interrupts
    return time;
}
