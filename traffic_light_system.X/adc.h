/*
 * Filename: adc.h
 * Author: George Doy
 * Date: Nov 2026
 * Revision Number: 2
 * Target Device: PIC18F452
 * Compiler: XC8
*/

#ifndef ADC_H
#define	ADC_H

#include <xc.h>

#define CAR 71 // Defines 'CAR' as a voltage threshold of 71/255 which is equivalent to 1.4V/5V 

// enum for switching between the different ADC input channels
typedef enum {
    ADC_MR1,
    ADC_MR2,
    ADC_SR1,
    ADC_SR2,
    ADC_NUM_CHAN
} adc_idx_t;

// list to store the different ADC channels
static const uint8_t adc_chans[ADC_NUM_CHAN] = {
    0b000, // RA0, Main Road Sensor 1
    0b010, // RA2, Main Road Sensor 2
    0b001, // RA1, Side Road Sensor 1
    0b011  // RA3, Side Road Sensor 2
};

extern volatile uint8_t adc_idx = 0;   // current index in the adc_chans list

// Function definitions
void configure_adc(void);   // configures the ADC SFRs
void switch_adc_chan(void);     // Handle a finished conversion

#endif	/* ADC_H */

