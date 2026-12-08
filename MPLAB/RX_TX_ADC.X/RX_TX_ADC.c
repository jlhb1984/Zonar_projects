/*
 * File:   RX_TX_ADC.c
 * Author: Jose.Hurtado
 *
 * Created on 8 de diciembre de 2026, 01:10 PM
 * Analog input: ADC0 PA0.
 * OC1A: PD5. * 
 * RX: PD0
 * TX: PD1.
 * Program read inforamtion from a sensor, save 24 data and send to PX with
 * RS232 output PD1.
 */

#include <avr/io.h>
#include <avr/interrupt.h> // Essential for ISR and sei().
#include <util/delay.h>

uint8_t dv_h[24]={0},dv_l[24]={0},i=0,j;

ISR(USART_RXC_vect)
{   
    PORTB = UDR;    
}

/*
ISR(INT0_vect) {
    PORTB &= ~(1<<PB0);
    //cli();
    TCCR1A=0b00000000;  //COM1A1_1,COM1A0_1,COM1B1_0,COM1B0_0,FOC1A_0,FOCIB_0,WGM11_0,WGN10_0.
    TCCR1B=0b00000000;  //ICNC1_0,ICES1_0,-,WGM13_0,WGM12_1,CS12_0,CS11_0,CS10_1.
    OCR1AH=0b00000000;  //Code only works if OCR1AH is loaded first.    
    OCR1AL=0b00000000;     
    TIMSK &= ~(1 <<OCIE1A);
    for (j=0;j<24;j++){
        while (!(UCSRA & (1 << UDRE)));
        UCSRA |= (1 << TXC);        
        UDR=dv_h[j];
        _delay_ms(1000);
    }
    UCSRB=0b00000000;
    PORTB|=(1<<PB0);    
    //sei();    
}
*/

ISR(ADC_vect){
    cli();
    //dv_l[i]=ADCL;
    if (i<24){
        dv_h[i]=ADCH;
        i=i+1;
        }    
    if (i>23){
        PORTB|=(1<<PB0);
        i=0;        
        }    
    ADCSRA=0b00001000;  //ADEN_1,ADCS_START_0,ADATE_0,ADIF,ADIE_1,ADPS2_0,ADPS1_0,ADPSO_0.
    UCSRB=0b10011000;   //RXCIE_1,TXCIE_0,UDRIE_0,RXEN_1,TXEN=1,UCSZ2_0,RXB8_0,TXB8_0

    while (!(UCSRA & (1 << UDRE)));
    UDR=ADCH;
    UCSRA |= (1 << TXC);        
    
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
    DDRD=0b01110010;    //OC2_IN,ICP1_OUT,OC1A_OUT,OC1B_OUT,INT1_IN,INT0_IN,TXD_OUT,RXD_IN.
    UDR=0;
    
    //MCUCR=0b00000011;   //RISING EDGE.
    //GICR=0b01000000;    //INT0 ENABLE.
    
    UBRRH=0b00000000;
    UBRRL=0b00011001;   //2400 BAUDIOS.
    
    TCCR1A=0b01000000;  //COM1A1_1,COM1A0_1,COM1B1_0,COM1B0_0,FOC1A_0,FOCIB_0,WGM11_0,WGN10_0.
    TCCR1B=0b00001101;  //ICNC1_0,ICES1_0,-,WGM13_0,WGM12_1,CS12_0,CS11_0,CS10_1.
    OCR1AH=0b00011100;  //Code only works if OCR1AH is loaded first.    
    OCR1AL=0b10011100;     
    TIMSK|=(1<<OCIE1A);
   
    UCSRA=0b00000000;   //RXC_0,TXC_0,UDRE_0,FE_0,DOR_0,PE_0,U2X_0,MPCM_0
    UCSRC=0b10000110;   //URSEL_1,UMSEL_0,UPM1_0,UPM_0,USBS_0,USCZ1_1,USCZ0_1,UCPOL_0
    UCSRB=0b10010000;   //RXCIE_1,TXCIE_0,UDRIE_0,RXEN_1,TXEN=1,UCSZ2_0,RXB8_0,TXB8_0
    
    sei();    
    
    while (1) {
    }
}