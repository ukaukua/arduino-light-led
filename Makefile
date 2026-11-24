MCU  = atmega328p
PORT = /dev/ttyACM0

main.hex: main.elf
	avr-objcopy -O ihex -R .eeprom main.elf main.hex

main.elf: main.c
	avr-gcc -mmcu=$(MCU) -Wall -Wextra -Os -o main.elf main.c

flash: main.hex
	avrdude -p $(MCU) -c arduino -P $(PORT) -b 115200 -U flash:w:main.hex:i

clean:
	rm -f main.elf main.hex

.PHONY: flash clean
