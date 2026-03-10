// File Name : switches.c
//
// Description: This file contains the code for handling switch presses and
// implementing debouncing mechanisms.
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
//#include  "DAC.h"
#include "switches.h"


//Variable declarations==========================================================
unsigned int okay_to_look_at_switch1;
unsigned int sw1_position;
unsigned int count_debounce_SW1;
unsigned int okay_to_look_at_switch2;
unsigned int sw2_position;
unsigned int count_debounce_SW2;
unsigned int shapes_count;
extern char display_line[4][11];
extern char *display[4];
unsigned int event;
volatile unsigned char display_changed;
volatile unsigned int pressed = 0; // Counter for button presses
unsigned int display_count;
volatile unsigned char display_changed;
extern char display_line[4][11];
volatile unsigned char update_display;
volatile char one_time;
volatile unsigned int Time_Sequence;

unsigned int event;
extern unsigned int state;
unsigned int t=0;
extern unsigned int clear_display;
extern char NCSU_str[10] = "NCSU  #1";
char display_line[4][11];
unsigned int baud_toggle;
char transmit_state;
extern volatile unsigned int switchpressed = OFF;


//------------------------------------------------------------------------------
// Port 4 interrupt for switch 1, it is disabled for the duration
// of the debounce time. Debounce time is set for 1 second
#pragma vector=PORT4_VECTOR
__interrupt void switch1_interrupt(void) {
// Switch 1
    if (P4IFG & SW1) {
        P4IE &= ~SW1;//Disable Switch 1
        P4IFG &= ~SW1;//Clear Switch 1 Flag
        TB0CCTL1 &= ~CCIFG; //Clear TimerB0 Interrupt Flag for Capture Compare Register 1
        TB0CCR1 = TB0R + TB0CCR1_INTERVAL;//Add Interval to TB0R for TB0CCR1
        TB0CCTL1 |= CCIE;//Enable TimerB0_1
        //P6OUT &= ~LCD_BACKLITE;
        TB0CCTL0 &= ~CCIE;


        clear_display = 1;
        USCI_A0_transmit();


    }
}



//------------------------------------------------------------------------------
// Port 2 interrupt for switch 2, it is disabled for the duration
// of the debounce time. Debounce time is set for 1 second
#pragma vector=PORT2_VECTOR
__interrupt void switch2_interrupt(void) {
// Switch 2
    if (P2IFG & SW2) {
        P2IE &= ~SW2;//Disable Switch 1
        P2IFG &= ~SW2;//Clear Switch 1 Flag
        TB0CCTL2 &= ~CCIFG; //Clear TimerB0 Interrupt Flag for Capture Compare Register 1
        TB0CCR2 = TB0R + TB0CCR2_INTERVAL;//Add Interval to TB0R for TB0CCR1
        TB0CCTL2 |= CCIE;//Enable TimerB0_1
        P6OUT &= ~LCD_BACKLITE;
        TB0CCTL0 &= ~CCIE;
        /*P2OUT |= IR_LED; // Initial Value = Low / Off
        P2DIR |= IR_LED; // Direction = input*/
        state = SEARCH;

        if (baud_toggle) {
            baud_toggle = 0;
            UCA0BRW = 17;                   //460,800 baud
            UCA0MCTLW = 0x4A00;
        }
        else {
            baud_toggle = 1;
            UCA0BRW = 4;                    // 115,200 baud
            UCA0MCTLW = 0x5551;
        }



        clear_display = 1;
    }
//------------------------------------------------------------------------------
}




//===============================================================================

//Function declarations==========================================================

void Switches_Process(void);
void Switch1_Process(void);
void Switch2_Process(void);

//===============================================================================

void Switches_Process(void){
//------------------------------------------------------------------------------
// This function calls the individual Switch Functions
//------------------------------------------------------------------------------
Switch1_Process();
Switch2_Process();
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
void Switch1_Process(void){
//------------------------------------------------------------------------------
// Switch 1 Configurations
//------------------------------------------------------------------------------
    if (okay_to_look_at_switch1 && sw1_position){
        if (!(P4IN & SW1)){
            sw1_position = PRESSED;
            okay_to_look_at_switch1 = NOT_OKAY;
            count_debounce_SW1 = DEBOUNCE_RESTART;

            UCA0BRW = 4;                    // 115,200 baud
            UCA0MCTLW = 0x5551;

            strcpy(display_line[3], " 115200 b ");
            display_changed = TRUE;

        }
    }
    if (count_debounce_SW1 <= DEBOUNCE_TIME){
        count_debounce_SW1++;
    }else{
        okay_to_look_at_switch1 = OKAY;
        if (P4IN & SW1){
            sw1_position = RELEASED;
        }
    }
}
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
void Switch2_Process(void){
//------------------------------------------------------------------------------
// Switch 2 Configurations
//------------------------------------------------------------------------------
    if (okay_to_look_at_switch2 && sw2_position){
        if (!(P2IN & SW2)){
            sw2_position = PRESSED;
            okay_to_look_at_switch2 = NOT_OKAY;
            count_debounce_SW2 = DEBOUNCE_RESTART;

        }
    }
    if (count_debounce_SW2 <= DEBOUNCE_TIME){
        count_debounce_SW2++;
    }else{
        okay_to_look_at_switch2 = OKAY;
        if (P2IN & SW2){
            sw2_position = RELEASED;
        }
    }
}
//------------------------------------------------------------------------------

