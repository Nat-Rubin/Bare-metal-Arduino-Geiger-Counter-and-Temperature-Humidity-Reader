# Bare-metal-Arduino-Geiger-Counter-and-Temperature-Humidity-Reader
Geiger counter and temperature/humidity collection with the RadiationD v1.1 (CAJOE) Geiger Counter Module and the DHT22 using bare-metal Arduino with the Arduino UNO.

Written in C.

Needs avr libraries and compiler to compile properly.

The Geiger counter has four modes of displaying information: CPS (counts per second), CPM (counts per minute), CPH (counts per hour) and uSv (microSieverts). The Geiger counter can also be set to different “sensitivities” which are the times allocated to counting ticks before giving a reading. Sensitivities range from 1 second up to 300 seconds.

The humidity and temperature are collected using the DHT22. They are displayed as a percent and in Celsius, respectively.

For display, a 16x2 LCD is used. I2C implementation is not yet included.

The project includes custom firmware for the display and the DHT22.
