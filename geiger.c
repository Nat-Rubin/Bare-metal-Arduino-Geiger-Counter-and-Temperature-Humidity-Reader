#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/sfr_defs.h>
#include <util/atomic.h>
#include <util/delay.h>

#include "utils/UART.h"
#include "externalInterrupt.h"
#include "utils/sysTime.h"
#include "utils/16x2_LCD.h"
#include "utils/DHT22.h"

#define SERIALPORT 9600
#define DEBOUNCE_DELAY 50  // ms
#define TOTAL_SENSITIVITIES 7
#define TOTAL_COUNTERS 4

#define COUNT_ROW 0
#define COUNT_COL 0
#define SENSITIVITY_ROW 0
#define SENSITIVITY_COL 13

#define HUMIDITY_ROW 1
#define HUMIDITY_COL 0
#define TEMP_ROW 1
#define TEMP_COL 8

#define HT_INTERVAL_MS 60000

void displayHandT(s16x2_LCD *lcd, sDHT22 *dht);

const float sensitivityScaleArray[TOTAL_SENSITIVITIES] = {1.0, 2.0, 5.0, 10.0, 30.0, 60.0, 300.0};

volatile uint64_t totalCounts = 0;
volatile uint32_t cps = 0;
volatile uint16_t sensitivityTimerCount = 0;
volatile bool triggerIsDecayDetected = false;
volatile bool trigger1SecTimer = false;
volatile bool timerToggle = false;

static uint32_t last1SecCountTime = 0;
static uint32_t lastSensitivityTimerCount = 0;
static uint32_t lastTimeButtonStateChanged = 0;
static uint32_t lastTimeButton2StateChanged = 0;

enum count {
    e_cps,
    e_cpm,
    e_cph,
    e_ms,  // micro Sieverts
};

enum enumSensitivity {
  e_1sec,
  e_2sec,
  e_5sec,
  e_10sec,
  e_30sec,
  e_1min,
  e_5min,
};

typedef struct {
    uint8_t pin;
    bool lastReading;
    bool stable;
    uint32_t lastChange;
} Button;

bool buttonPressed(Button *b);
uint32_t getCps(void);
uint32_t getTotalCount(void);
void resetCps(void);

int main(void) {
    cli();
    sysTime_init();
    UART_init(SERIALPORT);
    DHT22_init(10);
    externalInterrupt_init(2);

    DDRD &= ~_BV(DDD2);  // input, bit 2 is set to 0 (probably 0 by default)
    DDRB &= ~_BV(DDB3);
    DDRB &= ~_BV(DDB4);
    PORTD &= ~_BV(PORTD2);
    PORTB |= _BV(PORTB3);
    PORTB |= _BV(PORTB4);

    sei();
    printString("Serial is connected to port ");
    printIntln(SERIALPORT);

    Button b = {12, 0, 0, 0};
    Button b1 = {11, 0, 0, 0};
    b.lastChange = sysTime();
    b1.lastChange = sysTime();

    s16x2_LCD lcd = LCD_init_4bMode(false, 8, 255, 7, 6, 5, 4, 3);
    sDHT22 dht = DHT22_getData();
    displayHandT(&lcd, &dht);
    
    enum count currCountDisplay = e_cps;
    enum enumSensitivity sensitivity = e_1sec;
    uint32_t lastCps = 0;
    float cpsWithSensitivity = 0.0;
    uint32_t HTCounter = 0;
    char countBuffer[12];
    char sensitivityBuffer[4];

    for (;;) {
        uint32_t currTime = sysTime();
        HTCounter = sysTime();
        
        if (currTime - last1SecCountTime >= 1000) {
            last1SecCountTime = currTime;

            printString("sensitivity stats: " );
            printIntln((int)sensitivityScaleArray[sensitivity]);

            if (currTime - lastSensitivityTimerCount >= (uint32_t)sensitivityScaleArray[sensitivity] * 1000) {
                lastSensitivityTimerCount = currTime;
                lastCps = getCps();
                resetCps();
            }

            cpsWithSensitivity = (float)lastCps / (sensitivityScaleArray[sensitivity]);
            printIntln(cpsWithSensitivity);

            float res = 0;
            switch (currCountDisplay) {
            case e_cps:
                printString("CPS: ");
                printFloatln(cpsWithSensitivity);
                snprintf(countBuffer, sizeof(countBuffer), "CPS: %.2f", cpsWithSensitivity);
                LCD_write(&lcd, COUNT_ROW, COUNT_COL, countBuffer);
                break;
            case e_cpm:
                res = cpsWithSensitivity * 60;
                printString("CPM: ");
                printIntln(res);
                snprintf(countBuffer, sizeof(countBuffer), "CPM: %.2f", res);
                LCD_write(&lcd, COUNT_ROW, COUNT_COL, countBuffer);
                break;
            case e_cph:
                res = cpsWithSensitivity * 60 * 24;
                printString("CPH: ");
                printIntln(res);
                snprintf(countBuffer, sizeof(countBuffer), "CPH: %.2f", res);
                LCD_write(&lcd, COUNT_ROW, COUNT_COL, countBuffer);
                break;
            case e_ms:
                res = cpsWithSensitivity * 60.0f / 151.0f;  // 151CPM = 1uSv/h
                printString("uSv: ");
                printFloatln(res);
                snprintf(countBuffer, sizeof(countBuffer), "uSv: %.2f", res);
                LCD_write(&lcd, COUNT_ROW, COUNT_COL, countBuffer);
                break;
            }
            printString("Total count: ");
            printIntln(getTotalCount());
        }
        
        if (buttonPressed(&b)) {
            currCountDisplay = ((currCountDisplay + 1) % TOTAL_COUNTERS);
        }

        if (buttonPressed(&b1)) {
            sensitivity = ((sensitivity + 1) % TOTAL_SENSITIVITIES);
            uint32_t newSensitivity = (uint32_t)sensitivityScaleArray[sensitivity];
            printString("Changed sensitivity to ");
            printIntln(newSensitivity);
            snprintf(sensitivityBuffer, sizeof(sensitivityBuffer), "%lus", newSensitivity);
            LCD_write(&lcd, SENSITIVITY_ROW, SENSITIVITY_COL, sensitivityBuffer);
        }

        if (HTCounter >= HT_INTERVAL_MS) {
            dht = DHT22_getData();
            displayHandT(&lcd, &dht);
        }
    }     
}

/**
 * @brief Displays DHT22 results
 * 
 * Displays the relative humidity and temperature (in celsius) retrieved from the DHT22 in DHT22_getData().
 * DHT22_getData() is not called within displayHandT and must be called prior to calling this function.
 * 
 * @param lcd LCD onto which to display data
 * @param dht DHT struct containing the data to display given from DHT22_getData()
 */
void displayHandT(s16x2_LCD *lcd, sDHT22 *dht) {
    char hBuffer[16];
    char tBuffer[16];
    
    snprintf(hBuffer, sizeof(hBuffer), "RH: %.1f%%", dht->humidity);
    snprintf(tBuffer, sizeof(tBuffer), "T: %.1fc", dht->temp);
    
    printString("RH: ");
    printFloatln(dht->humidity);
    printString("T: ");
    printFloatln(dht->temp);

    LCD_write(lcd, HUMIDITY_ROW, HUMIDITY_COL, hBuffer);
    LCD_write(lcd, TEMP_ROW, TEMP_COL, tBuffer);
}

/**
 * @brief Pressed Button functionality.
 * 
 * Checks if a Button has been pressed. Includes rebouncing.
 * 
 * @param b Button struct.
 * @returns true if a press is detected through the port that the button is connected to.
 */
bool buttonPressed(Button *b) {
    bool reading;
    if (b->pin <= 7)
        reading = !(PIND & _BV(b->pin));
    else if (b->pin <= 14)
        reading = !(PINB & _BV(b->pin - 8));
    uint32_t currTime = sysTime();

    if (reading != b->lastReading) {
        b->lastReading = reading;
        b->lastChange = currTime;
    }
    if (currTime - b->lastChange >= DEBOUNCE_DELAY && reading != b->stable) {
        b->stable = reading;
        return reading;
    }
    return false;
}

ISR(INT0_vect) {
    cps++;
    totalCounts++;
}

uint32_t getCps(void) {
    uint32_t n;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        n = cps;
    }
    return n;
}

void resetCps(void) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        cps = 0;
    }
}

uint32_t getTotalCount(void) {
    uint32_t n;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        n = totalCounts;
    }
    return n;
}
