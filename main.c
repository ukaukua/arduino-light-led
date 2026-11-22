#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define LED_PIN PB0

#define THRESHOLD_ON 400
#define THRESHOlD_OFF 500

int main(void){
    DDRB |= (1 << PB5);

    while(1){
        PORTB |= (1<< PB5);
        _delay_ms(500);
        PORTB &= ~(1<<PB5);
        _delay_ms(500);
    }
}


/*
unsigned char x = 0;


int convert_analog_to_digital(void){
    ADMUX |= (1<<REFS0);
    ADMUX &= ~(1<<REFS1);
    ADMUX |= ADLAR;
    ACSRA |= ADSC;
    while (ACSRA & (1<<ADSC)){}
    x = ADCH;
}
*/
