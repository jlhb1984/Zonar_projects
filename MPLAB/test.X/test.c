/*
 * File:   test.c
 * Author: Jose.Hurtado
 *
 * Created on 5 de diciembre de 2026, 06:12 AM
 * Analog input: ADC0 PA0.
 * INT0: PD2.
 * OC1A: PD5.
 * TX: PD1.
 * TIMER1 COMP ON: PB0.
 * Program read inforamtion from a sensor, save 24 data and send to PC with
 * RS232 output PD1.
 */
/*
 * File:   TSO_TRAINING.c
 * Author: Jose.Hurtado
 *
 * Created on 8 de diciembre de 2026, 08:13 AM * 
 * Analog input: ADC0 PA0.
 * PORTB: Shows ADCH value.
 * RX: PD0.
 * TX: PD1
 * OC1A: PD5. * 
 */

#include <avr/io.h>
#include <avr/interrupt.h> // Essential for ISR and sei().
#include <util/delay.h>

uint8_t dv_h[24]={0},dv_l[24]={0},i=0,j;

ISR(ADC_vect){
    cli();
    //dv_l[i]=ADCL;
    PORTB=ADCH;
    PORTC=ADCL>>2;
    ADCSRA=0b00001000;  //ADEN_1,ADCS_START_0,ADATE_0,ADIF,ADIE_1,ADPS2_0,ADPS1_0,ADPSO_0.
    while (!(UCSRA & (1 << UDRE)));
    UDR=ADCH;
    UCSRA |= (1 << TXC);        
    _delay_ms(1000);
    while (!(UCSRA & (1 << UDRE)));
    UDR=ADCL;
    UCSRA |= (1 << TXC);        
    _delay_ms(1000);
    //UCSRB=0b00000000;    
    sei();
}

ISR(TIMER1_COMPA_vect){
    cli();    
    //PORTB|=(1<<PB0);
    ADMUX=0b01100000;   //REFS1_0,RFS0_1,ADLAR_0,MUX4_0,MUX3_0,MUX2_0,MUX1_0,MUX0_0 RIGHT ADJUSTED TO BETTER REOLUTION.
    ADCSRA=0b11001000;  //ADEN_1,ADCS_START_0,ADATE_0,ADIF,ADIE_1,ADPS2_0,ADPS1_0,ADPSO_0.
    sei();
}

int main(void) {
    /* Replace with your application code */
    DDRA=0b11111110;
    DDRB=0b11111111;
    DDRC = (1 << PC5) | (1 << PC4);;
    DDRD=0b01110010;    //OC2_IN,ICP1_OUT,OC1A_OUT,OC1B_OUT,INT1_IN,INT0_IN,TXD_OUT,RXD_IN.
    UDR=0;
    
    MCUCR=0b00000011;   //RISING EDGE.
    GICR=0b01000000;    //INT0 ENABLE.
    
    UBRRH=0b00000000;
    UBRRL=0b00011001;   //2400 BAUDIOS.
    
    TCCR1A=0b01000000;  //COM1A1_1,COM1A0_1,COM1B1_0,COM1B0_0,FOC1A_0,FOCIB_0,WGM11_0,WGN10_0.
    TCCR1B=0b00001101;  //ICNC1_0,ICES1_0,-,WGM13_0,WGM12_1,CS12_0,CS11_0,CS10_1.
    OCR1AH=0b00000001;  //Code only works if OCR1AH is loaded first.    
    OCR1AL=0b11111111;     
    TIMSK|=(1<<OCIE1A);
   
    UCSRA=0b00000000;   //RXC_0,TXC_0,UDRE_0,FE_0,DOR_0,PE_0,U2X_0,MPCM_0
    UCSRC=0b10000110;   //URSEL_1,UMSEL_0,UPM1_0,UPM_0,USBS_0,USCZ1_1,USCZ0_1,UCPOL_0
    UCSRB=0b00001000;   //RXCIE_0,TXCIE_0,UDRIE_0,RXEN_0,TXEN=1,UCSZ2_0,RXB8_0,TXB8_0
    
    sei();    
    
    while (1) {
    }
}