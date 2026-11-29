#ifndef MAIN_C
#define MAIN_C

#include <stdint.h>
#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR (F_CPU/16/BAUD-1)
#include <avr/io.h>
#include <util/delay.h>

#include "adc.h"
#include "uart.h"

#define LED_PIN PB5

#define THRESHOLD_OFF 128
#define THRESHOLD_ON 100

char* msg  = "Analog to digital conversion result: ";

int main(void){
    DDRB |= (1 << LED_PIN); // Set data direction registerB pin 5 to write mode.
    adc_init();
    uart_init(MYUBRR);

    while(1){
        uint8_t x = adc_read();
        if (x > THRESHOLD_OFF){
            PORTB &= ~(1<<LED_PIN);
        }
        else if (x < THRESHOLD_ON){
            PORTB |= (1<<LED_PIN);
        }
        uart_send_string(msg);
        uart_send_number(x);
        uart_send_char('\n'); // Send a newline.
        uart_send_char('\r'); // Change to row beginning.
        _delay_ms(200);
    }
}

#endif
