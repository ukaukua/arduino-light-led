MCU    = atmega328p
PORT   = /dev/ttyACM0
TARGET = main

CC       = avr-gcc
CFLAGS   = -mmcu=$(MCU) -Os -Wall -Wextra
DEPFLAGS = -MMD -MP

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(TARGET).hex

$(TARGET).hex: $(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@

$(TARGET).elf: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c -o $@ $<

size: $(TARGET).elf
	avr-size --format=avr --mcu=$(MCU) $<

flash: $(TARGET).hex
	avrdude -p $(MCU) -c arduino -P $(PORT) -b 115200 -U flash:w:$<:i

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET).elf $(TARGET).hex

-include $(DEPS)

.PHONY: all size flash clean
