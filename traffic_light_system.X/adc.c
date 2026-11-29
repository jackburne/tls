/*
 * Filename: adc.c
 * Author: George Doy
 * Date: Nov 2026
 * Revision Number: 2
 * Target Device: PIC18F452
 * Compiler: XC8
*/

//Included Files
#include <xc.h>
#include <stdbool.h>
#include "adc.h"


volatile uint8_t adc_idx = 0;


void switch_adc_chan() {
    // If we have reached the final enum (which represents the length of the list),
    // start from 0 (MR1) again
    if (++adc_idx >= ADC_NUM_CHAN) {
        adc_idx = 0;
    }
    ADCON0bits.CHS = adc_chans[adc_idx];
}


void configure_adc() {
    TRISA=0b00001111; // sets up RA0, RA1, RA2 and RA3 as inputs
    ADCON1bits.PCFG=0b0010; // PCFG (Port configuration) sets up pins  RA0, RA1, RA2 and RA3 as Analogue.
    ADCON0bits.CHS = adc_chans[0]; // Selects Analogue input channel AN0, Always start at MR sensor 1
    ADCON0bits.ADCS0 = 0; // Clock select lsb=0
    ADCON0bits.ADCS1 = 1; // Clock select mid bit=1
    ADCON1bits.ADCS2 = 1; // Clock select msb=1. 110 input to ADCS means the clock frequency is Fosc/64.
    ADCON1bits.ADFM = 0; // Left justification. 8 bit output can be read directly from ADRESH
    ADCON0bits.ADON = 1; // Initialises the ADC allowing it to operate.
    
    //Interrupt Set-up
    PIE1bits.ADIE = 1; // Enables ADC interrupt
    IPR1bits.ADIP = 0; // Set ADC to Low Priority interrupt
    // jdb: INCON settings from George moved to the main setup so it doesn't break my settings
    // Timer set up (Using default PIC18F452 values for prescaling)
    PIE1bits.TMR1IE = 1; // timer 1 interrupt is enabled
    PIR1bits.TMR1IF = 0; // timer 1 flag is cleared
}
