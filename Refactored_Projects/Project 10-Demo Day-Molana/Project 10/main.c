#include "LCD.h"
#include "Timers.h"
#include "functions.h"
#include "macros.h"
#include "msp430.h"
#include "ports.h"
#include "strings.h"
#include "switches.h"
#include "wheels.h"

// global state variables (externs are defined elsewhere)
extern unsigned int displayclr;
extern unsigned int IotTime;
extern unsigned int initialize_done;
extern volatile char commanding_send;
extern unsigned int state;

// local globals
char display_line[4][11];
volatile unsigned char display_changed;
char transmit_state;
unsigned int wheel_move;
char forward;
unsigned int okay_to_look_at_switch1;
unsigned int sw1_position;
unsigned int  Motor;
unsigned int  clear_display;


void main(void) {
    InitializeHardware();
    Clr_Display();

    // kick off UART0
    USCI_A0_transmit();

    InitializeState();

    // turn on the IR LED
    P2OUT |= IR_LED;

    // main “while” OS loop
    while (ALWAYS) {
        Display_Process();
        P3OUT ^= TEST_PROBE;    // diagnostic toggle
        SaveMeFets();
        IOTSTUFF();
        if (displayclr) {
            Clr_Display();
        }
    }
}

static void InitializeHardware(void) {
    // disable GPIO high-impedance
    PM5CTL0 &= ~LOCKLPM5;

    // bring up subsystems
    Init_Ports();
    Init_Clocks();
    Init_Conditions();
    Init_Timers();
    Wheels_Stop();
    Init_LCD();
    Init_ADC();
    Init_Serial_UCA0();
    Init_Serial_UCA1();
}

static void InitializeState(void) {
    // initial runtime/movement
    transmit_state = WAIT;
    motor_off();
    wheel_move    = 0;
    forward       = TRUE;

    // switch‐1
    okay_to_look_at_switch1 = 1;
    sw1_position            = 1;

    // IOT
    IotTime         = 0;
    initialize_done = 0;
    commanding_send = WAIT;
    state           = WAIT;
}

