#include "uart.h"


void uart_init(unsigned int ubrr){
    // Setting baud rate
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    // Enable transmitter
    UCSR0B = (1<<TXEN0);
    // Set frame format: 8 data, 2 stop bit
    UCSR0C = (1 << USBS0) | (3<<UCSZ00);
}

void uart_send_char(unsigned char c){
    while (!(UCSR0A & (1<<UDRE0))) // Waiting for empty transmit buffer
        ;
    UDR0 = c;
}

void uart_send_string(char* s){
    while (*s != '\0'){
        uart_send_char(*s);
        s++;
    }
}

unsigned char uint8_t_to_ascii(unsigned char num){
    return num + 48;
}

void uart_send_number(uint8_t n){
    unsigned char digits [3] = {255,255,255};
    uint8_t i = 0;
    while (n >= 10){
        digits[i] = uint8_t_to_ascii(n % 10);
        n = n / 10;
        i++;
    }
    digits[i] = uint8_t_to_ascii(n);

    while (i > 0){
        uart_send_char(digits[i]);
        i--;
    }
    uart_send_char(digits[i]);
}
