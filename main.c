#define F_CPU 16000000UL
#include <avr/io.h>

#define LED_PIN PB5

#define THRESHOLD_ON 128
#define THRESHOLD_OFF 100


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

    while(1){
        uint8_t x = adc_read();
        if (x > THRESHOLD_ON){
            PORTB &= ~(1<<PB5);
        }
        else if (x < THRESHOLD_OFF){
            PORTB |= (1<<PB5);
        }
    }
}
