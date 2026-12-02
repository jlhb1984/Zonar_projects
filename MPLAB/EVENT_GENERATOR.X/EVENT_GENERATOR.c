/*
 * File:   EVENT_GENERATOR.c
 * Author: Jose.Hurtado
 *
 * Created on 2 de diciembre de 2026, 03:34 PM
 */

#include <avr/io.h>
#include <avr/interrupt.h> // Essential for ISR and sei().

int ind=0;

ISR(TIMER1_COMPA_vect){
    cli();
    ind=ind+1;
    if (ind>20){
        PORTB |= (1 << PB0);    // Set PB0 HIGH
    }
    if (ind>40){
       PORTB &= ~(1 << PB0);   // Set PB0 LOW
       ind=0;
    }           
    
    //PORTB |= (1 << PB0);    // Set PB0 HIGH     
    sei();
}

int main(void)
{
    DDRB |= (1 << PB0);    // Configure PB0 as output
    DDRD |= (1 << PD5);
    PORTB &= ~(1 << PB0);   // Set PB0 LOW
    TCCR1A=0b01000000;  //COM1A1_1,COM1A0_1,COM1B1_0,COM1B0_0,FOC1A_0,FOCIB_0,WGM11_0,WGN10_0.
    TCCR1B=0b00001101;  //ICNC1_0,ICES1_0,-,WGM13_0,WGM12_1,CS12_0,CS11_0,CS10_1.
    OCR1AL=0b11111111;
    OCR1AH=0b11111111;
    TIMSK|=(1<<OCIE1A);     
        
    while(1)
    {
        sei();              
        //_delay_ms(1000);
        //
        //_delay_ms(1000);
    }
}