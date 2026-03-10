/*
 * ADC.c - Analog-to-Digital Converter implementation for MSP430
 *
 * This file contains functions for initializing and reading ADC values,
 * converting values to BCD format, and detecting black lines using sensors.
 *
 *  Created on: Mar 2, 2025
 *      Author: torab
 */

#include "msp430.h"
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"
#include "strings.h"
#include "wheels.h"
#include "Timers.h"
#include "switches.h"

// ADC measurement variables
volatile unsigned int ADC_Channel;      // Current ADC channel being sampled
volatile unsigned int ADC_Left_Detect;  // Left sensor detection value
volatile unsigned int ADC_Right_Detect; // Right sensor detection value
volatile unsigned int ADC_Thumb = 0;    // Thumbwheel sensor detection value

// Line detection flags
volatile unsigned int blackleft;       // Left sensor black line detection flag
volatile unsigned int blackright;      // Right sensor black line detection flag
volatile unsigned int blacklinefound;  // Global black line detection flag
extern volatile unsigned int pressed;  // Button press status flag

// Sensor value storage
int Left;   // Stored left sensor value
int Right;  // Stored right sensor value

// Buffer for ADC values in BCD format
char adc_char[10];  // Stores converted BCD values for display

void Init_ADC(void) {
    ADCCTL0 = 0;
    ADCCTL0 |= ADCSHT_2 | ADCMSC | ADCON;

    ADCCTL1 = 0;
    ADCCTL1 |= ADCSHS_0 | ADCSHP | ADCDIV_0 | ADCSSEL_0 | ADCCONSEQ_0;

    ADCCTL2 = 0;
    ADCCTL2 |= ADCPDIV0 | ADCRES_2;

    ADCMCTL0 |= ADCSREF_0 | ADCINCH_2;
    ADCIE |= ADCIE0;
    ADCCTL0 |= ADCENC | ADCSC;
}

void HexToBCD(int hex_value) {
    int value;
    int i;
    for(i = 0; i < 4; i++) {
        adc_char[i] = '0';
    }

    value = 0;
    while (hex_value > 999) {
        hex_value -= 1000;
        value++;
        adc_char[0] = 0x30 + value;
    }

    value = 0;
    while (hex_value > 99) {
        hex_value -= 100;
        value++;
        adc_char[1] = 0x30 + value;
    }

    value = 0;
    while (hex_value > 9) {
        hex_value -= 10;
        value++;
        adc_char[2] = 0x30 + value;
    }

    adc_char[3] = 0x30 + hex_value;
}

#pragma vector = ADC_VECTOR
__interrupt void ADC_ISR(void) {
    switch(__even_in_range(ADCIV, ADCIV_ADCIFG)) {
        case ADCIV_ADCIFG:
            ADCCTL0 &= ~ADCENC;
            switch (ADC_Channel++) {
                case 0:
                    ADCMCTL0 &= ~ADCINCH_2;
                    ADCMCTL0 |= ADCINCH_3;
                    ADC_Left_Detect = ADCMEM0 >> 2;
                    if(pressed == 1 || pressed == 2) {
                        Left = ADC_Left_Detect;
                    }
                    break;

                case 1:
                    ADCMCTL0 &= ~ADCINCH_3;
                    ADCMCTL0 |= ADCINCH_5;
                    ADC_Right_Detect = ADCMEM0 >> 2;
                    if(pressed == 1 || pressed == 2) {
                        Right = ADC_Right_Detect;
                    }
                    break;

                case 2:
                    ADCMCTL0 &= ~ADCINCH_5;
                    ADCMCTL0 |= ADCINCH_2;
                    ADC_Thumb = ADCMEM0 >> 2;
                    ADC_Channel = 0;
                    break;
            }
            ADCCTL0 |= ADCENC | ADCSC;
            break;
    }
}

void LineDetect(void) {
    if(ADC_Left_Detect >= 500) {
        blackleft = TRUE;
        blacklinefound = TRUE;
    } else {
        blackleft = FALSE;
    }

    if(ADC_Right_Detect > 500) {
        blackright = TRUE;
        blacklinefound = TRUE;
    } else {
        blackright = FALSE;
    }
}
