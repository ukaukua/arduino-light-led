#include <stdint.h>
#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR (F_CPU/16/BAUD-1)
#include <avr/io.h>
#include <avr/sleep.h>
#include <util/delay.h>



#define LED_PIN PB5

#define THRESHOLD_ON 128
#define THRESHOLD_OFF 100

char* msg  = "Analog to digital conversion result: ";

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
        while (!(UCSR0A & (1<<UDRE0)))
        ;
    UDR0 = c;
}

void uart_send_string(char* s){
    char* ptr = s;
    while (*ptr != '\0'){
        uart_send_char(*ptr);
        ptr++;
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
    uart_send_char('\n'); // Send a newline.
    uart_send_char('\r'); // Send a newline.
}

void init_adc(void){
    ADCSRA |= (1 << ADEN); // Enable analog to digital conversion

    ADMUX |= (1 << REFS0);
    ADMUX &= ~(1<<REFS1); // These two set reference high voltage to be AVCC
    ADMUX &= 0xF0; // Selecting the Arduino A0 pin as input

    ADMUX |= (1 << ADLAR); // Selecting the 8 bit version of output

    ADCSRA |= 0b0111; // Prescaling the clock by 128 to get into the wanted range.
}

uint8_t adc_read(void){
    uint8_t x = 0;
    ADCSRA |= (1 << ADSC); // Initiate a single conversion

    while (ADCSRA & (1 << ADSC)){} // Wait for the conversion to end
    x = ADCH; // Once conversion is done, read the result
    return x;
}

int main(void){
    DDRB |= (1 << PB5); // Set data direction registerB pin 5 to write mode.
    init_adc();
    uart_init(MYUBRR);

    while(1){
        uint8_t x = adc_read();
        if (x > THRESHOLD_ON){
            PORTB &= ~(1<<PB5);
        }
        else if (x < THRESHOLD_OFF){
            PORTB |= (1<<PB5);
        }
        uart_send_string(msg);
        uart_send_number(x);
        _delay_ms(200);
    }
}
