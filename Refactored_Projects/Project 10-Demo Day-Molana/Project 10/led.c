// File Name : led.c
//
// Description: This file contains the Initialization for the LEDs
//
// Created on: Jan, 2025
// Author: Molana Torabi

#include  "msp430.h"
#include  "functions.h"
#include  "LCD.h"
#include  "ports.h"
#include  "macros.h"
#include "strings.h"
#include "wheels.h"
#include "Timers.h"
#include "switches.h"


extern char adc_char[4];
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
volatile char IOT_Ring_Rx[SMALL_RING_SIZE];
char display_line[4][11];

void transmit_receive(char lineChar, char loc) {
    int row = lineChar - '1';
    int i;

    if (row < 0 || row > 3 || loc > 9) {
        return;
    }

    for (i = 0; i < 9 && loc + i < 10 && IOT_Ring_Rx[i] != '\0'; ++i) {
        display_line[row][loc + i] = IOT_Ring_Rx[i];
    }

    display_changed = TRUE;
}



void Init_LEDs(void){
//------------------------------------------------------------------------------
// LED Configurations
//------------------------------------------------------------------------------
// Turns on both LEDs
  P1OUT &= ~RED_LED;
  P6OUT &= ~GRN_LED;
//------------------------------------------------------------------------------
}


