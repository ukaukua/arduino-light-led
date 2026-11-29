#ifndef UART_H
#define UART_H

#include "config.h"



void uart_init(unsigned int ubrr);

void uart_send_char(unsigned char c);

void uart_send_string(char* s);

unsigned char uint8_t_to_ascii(unsigned char num);

void uart_send_number(uint8_t n);

#endif
