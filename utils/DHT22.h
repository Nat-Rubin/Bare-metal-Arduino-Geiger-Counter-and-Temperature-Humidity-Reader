#ifndef DHT22_H
#define DHT22_H

#include <stdint.h>

typedef struct {
    float humidity;
    float temp;
} sDHT22;

void DHT22_init(uint8_t pin);
sDHT22 DHT22_getData();


#endif