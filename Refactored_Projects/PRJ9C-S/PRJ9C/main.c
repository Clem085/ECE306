/*
 * main.c - Main Routine "While" Operating System
 * Salena Price, Jan 2025
 * Built with Code Composer Version: CCS12.4.0.00007_win64
 */

#include "msp430.h"
#include <string.h>
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"
#include "IOT.h"

// -----------------------------------------------------------------------------
// Function Prototypes
// -----------------------------------------------------------------------------
void main(void);
void Init_Conditions(void);
void Display_Process(void);
void Init_LEDs(void);
void Carlson_StateMachine(void);
void wheels_off(void);
void wheels_forward(void);
void wheels_reverse(void);
void Buffer_Process(void);

// -----------------------------------------------------------------------------
// Global Variables
// -----------------------------------------------------------------------------

// --- Display ---
char display_line[4][11];
char *display[4];
unsigned char display_mode;
unsigned char display_changed;
unsigned char update_display;
unsigned int update_display_count;

// --- Timing ---
unsigned int Time_Sequence;
unsigned int Last_Time_Sequence;
extern volatile unsigned int cycle_time;
extern volatile unsigned int time_change;
unsigned int blink_count;
char one_time;

// --- Wheels / Motion ---
unsigned int wheel_move;
char forward;
char slow_input_down;

// --- ADC ---
extern unsigned int ADC_Left_Detect;
extern unsigned int ADC_Right_Detect;
extern unsigned int ADC_Thumb;
extern unsigned int adc_char[];
unsigned int ADC_Channel;
unsigned int from_AD3;
unsigned int to_AD3;

// --- Switches ---
extern volatile unsigned int sw1_position;
extern volatile unsigned int okay_to_look_at_switch1;
extern unsigned int sw2_position;
extern volatile unsigned int okay_to_look_at_switch2;

// --- System State ---
extern unsigned int shapes;
extern unsigned int state;
extern unsigned int Motor_Count;
extern unsigned int start_pressed;
extern unsigned int IOT_timer;
unsigned int Message_State;
unsigned int Switch_Press;

// --- Serial Communication ---
unsigned int tb_index;
unsigned int display_index;
unsigned int Baud_Rate;
char ring_buff[16];
unsigned int pb_index;
unsigned int TRANSMITTING;
unsigned int STARTCOUNT;
extern char process_buff[4][32];
extern unsigned int line;

// --- Misc ---
unsigned int Bringing_Up = 1;
unsigned int SW1pressed = 0;
unsigned int SW2pressed = 0;
char speed = 'A';
unsigned int test_value;
char chosen_direction;
char change;

// --- IOT / Pad ---
extern char pad;
extern unsigned int LF_BOARD_counter;
extern unsigned int LF_BOARD_Next;
unsigned int displayclr;
extern unsigned int following;

// -----------------------------------------------------------------------------
// Main Program
// -----------------------------------------------------------------------------
void main(void) {
    // Disable Watchdog Timer and Enable GPIO
    PM5CTL0 &= ~LOCKLPM5;

    // Initialize Hardware Modules
    Init_Ports();
    Init_Clocks();
    Init_Conditions();
    Init_Timers();
    Init_LCD();
    Init_Serial_UCA0(); // IOT UART
    Init_Serial_UCA1(); // USB UART

    // Initialize Wheels
    wheel_move = 0;
    forward = TRUE;
    wheels_off();
    one_time = 0;
    Motor_Count = 0;

    // Initialize Switches
    sw1_position = RELEASED;
    sw2_position = RELEASED;
    okay_to_look_at_switch1 = OKAY;
    okay_to_look_at_switch2 = OKAY;

    // Initialize IOT Settings
    pad = '0';
    LF_BOARD_counter = 0;
    LF_BOARD_Next = FALSE;
    displayclr = 0;
    following = 0;

    // Initialize ADC
    ADC_Channel = 0;

    // -------------------------------------------------------------------------
    // Main "While" Operating System
    // -------------------------------------------------------------------------
    while (ALWAYS) {
        Display_Process();            // Refresh LCD if needed
        P3OUT ^= TEST_PROBE;           // Toggle test probe pin for debug

        // Time-sequence update
        if (Last_Time_Sequence != Time_Sequence) {
            Last_Time_Sequence = Time_Sequence;
            cycle_time++;
            time_change++;
        }

        IOT_Process();                 // IOT Management and Command Handling
    }
}



