OBJ_DIR = build/obj
BIN_DIR = build/bin

FILE_C = geiger.c
FILE_O = $(OBJ_DIR)/geiger.o
FILE_HEX = $(BIN_DIR)/geiger.hex
FILE_BIN = $(BIN_DIR)/geiger.bin
LDFLAGS = -Wl,-u,vfprintf -lprintf_flt -lm


default:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)
	avr-gcc -Os -DF_CPU=16000000UL -mmcu=atmega328p -c -o $(FILE_O) $(FILE_C)
	avr-gcc -Os -DF_CPU=16000000UL -mmcu=atmega328p -c -o $(OBJ_DIR)/UART.o utils/UART.c
	avr-gcc -Os -DF_CPU=16000000UL -mmcu=atmega328p -c -o $(OBJ_DIR)/externalInterrupt.o externalInterrupt.c
	avr-gcc -Os -DF_CPU=16000000UL -mmcu=atmega328p -c -o $(OBJ_DIR)/sysTime.o utils/sysTime.c
	avr-gcc -Os -DF_CPU=16000000UL -mmcu=atmega328p -c -o $(OBJ_DIR)/16x2_LCD.o utils/16x2_LCD.c
	avr-gcc -Os -DF_CPU=16000000UL -mmcu=atmega328p -c -o $(OBJ_DIR)/DHT22.o utils/DHT22.c
	avr-gcc -mmcu=atmega328p -o $(FILE_BIN) $(FILE_O) $(OBJ_DIR)/UART.o $(OBJ_DIR)/externalInterrupt.o $(OBJ_DIR)/sysTime.o $(OBJ_DIR)/16x2_LCD.o $(OBJ_DIR)/DHT22.o $(LDFLAGS)
	avr-size -C --mcu=atmega328p $(FILE_BIN)
	avr-objcopy -O ihex -R .eeprom $(FILE_BIN) $(FILE_HEX)
	avrdude -F -V -c arduino -p ATMEGA328P -P /dev/cu.usbmodem2101 -b 115200 -U flash:w:$(FILE_HEX)

clean:
	rm -rf build