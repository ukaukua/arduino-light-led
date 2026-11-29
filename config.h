#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR (F_CPU/16/BAUD-1)
#include <avr/io.h>
#include <util/delay.h>


#define LED_PIN PB5

#define THRESHOLD_OFF 128
#define THRESHOLD_ON 100

#endif
