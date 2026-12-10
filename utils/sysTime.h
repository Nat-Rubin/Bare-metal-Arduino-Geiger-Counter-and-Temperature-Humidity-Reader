#ifndef SYSTIME_H
#define SYSTIME_H

#include <stdint.h>

/**
 * Initializes sysTime using TIMER0 to interrupt every ms.
 */
void sysTime_init(void);

/**
 * Gives the system time in ms.
 * 
 * @return Current sys time in ms.
 */
uint32_t sysTime(void);

#endif