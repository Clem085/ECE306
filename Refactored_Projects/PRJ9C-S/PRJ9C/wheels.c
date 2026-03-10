/*
 * wheels.c
 * Controls basic wheel and black-line following behavior.
 * Created on: Feb 4, 2025
 * Author: price
 */

#include "msp430.h"
#include <string.h>
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"

// External Variables
extern unsigned char display_changed;
extern char display_line[4][11];
extern unsigned int time_change;
extern unsigned int delay_start;
extern unsigned int ADC_Left_Detect;
extern unsigned int ADC_Right_Detect;
extern volatile unsigned int Time_Sequence;
extern volatile char commanding_send;
extern unsigned int RunTime_flag;
extern unsigned int movement;

// Local Globals
unsigned char requested_move = IDLE;
unsigned int FlagSpinR;
extern unsigned int FlagWait;
extern unsigned int RunTime;
unsigned int Waitcount;
unsigned int SpincountR = 0;
unsigned int lostCounter = 0;
unsigned int lost = 0;
unsigned int DirectionTurn = 0;
unsigned int state;

// -----------------------------------------------------------------------------
// Basic Wheel Control
// -----------------------------------------------------------------------------

void wheels_off(void) {
    P6OUT &= ~L_FORWARD;
    P6OUT &= ~R_FORWARD;
    P6OUT &= ~L_REVERSE;
    P6OUT &= ~R_REVERSE;
}

void wheels_forward(void) {
    P6OUT |= L_FORWARD;
    P6OUT |= R_FORWARD;
    P6OUT &= ~L_REVERSE;
    P6OUT &= ~R_REVERSE;
}

void wheels_CCW(void) {
    P6OUT &= ~L_FORWARD;
    P6OUT |= R_FORWARD;
    P6OUT &= ~L_REVERSE;
    P6OUT &= ~R_REVERSE;
}

void wheels_CW(void) {
    P6OUT |= L_FORWARD;
    P6OUT &= ~R_FORWARD;
    P6OUT &= ~L_REVERSE;
    P6OUT &= ~R_REVERSE;
}

void wheels_reverse(void) {
    P6OUT &= ~L_FORWARD;
    P6OUT &= ~R_FORWARD;
    P6OUT |= L_REVERSE;
    P6OUT |= R_REVERSE;
}

// -----------------------------------------------------------------------------
// Wheel Speed and Direction Controller
// -----------------------------------------------------------------------------

void wheel_movement(int direction) {
    switch (direction) {
        case 0: RIGHT_FORWARD_SPEED = WHEEL_OFF; RIGHT_REVERSE_SPEED = WHEEL_OFF;
                LEFT_FORWARD_SPEED  = WHEEL_OFF; LEFT_REVERSE_SPEED  = WHEEL_OFF; break;
        case 1: RIGHT_FORWARD_SPEED = SPEED; RIGHT_REVERSE_SPEED = WHEEL_OFF;
                LEFT_FORWARD_SPEED  = WHEEL_OFF; LEFT_REVERSE_SPEED  = WHEEL_OFF; break;
        case 2: RIGHT_FORWARD_SPEED = WHEEL_OFF; RIGHT_REVERSE_SPEED = SPEED;
                LEFT_FORWARD_SPEED  = WHEEL_OFF; LEFT_REVERSE_SPEED  = WHEEL_OFF; break;
        case 3: RIGHT_FORWARD_SPEED = WHEEL_OFF; RIGHT_REVERSE_SPEED = WHEEL_OFF;
                LEFT_FORWARD_SPEED  = SPEED; LEFT_REVERSE_SPEED    = WHEEL_OFF; break;
        case 4: RIGHT_FORWARD_SPEED = WHEEL_OFF; RIGHT_REVERSE_SPEED = WHEEL_OFF;
                LEFT_FORWARD_SPEED  = WHEEL_OFF; LEFT_REVERSE_SPEED  = SPEED; break;
        case 5: RIGHT_FORWARD_SPEED = SPEED; RIGHT_REVERSE_SPEED = WHEEL_OFF;
                LEFT_FORWARD_SPEED  = SPEED; LEFT_REVERSE_SPEED    = WHEEL_OFF; break;
        case 6: RIGHT_FORWARD_SPEED = WHEEL_OFF; RIGHT_REVERSE_SPEED = SPEED;
                LEFT_FORWARD_SPEED  = WHEEL_OFF; LEFT_REVERSE_SPEED  = SPEED; break;
        case 7: RIGHT_FORWARD_SPEED = SPEED; RIGHT_REVERSE_SPEED = WHEEL_OFF;
                LEFT_FORWARD_SPEED  = WHEEL_OFF; LEFT_REVERSE_SPEED  = SPEED; break;
        case 8: RIGHT_FORWARD_SPEED = WHEEL_OFF; RIGHT_REVERSE_SPEED = SPEED;
                LEFT_FORWARD_SPEED  = SPEED; LEFT_REVERSE_SPEED    = WHEEL_OFF; break;
        default: break;
    }
}

// -----------------------------------------------------------------------------
// Black-Line Intercept and Initial Behavior
// -----------------------------------------------------------------------------

// Start by driving forward until black line is detected
void start_movement(void) {
    wheel_movement(0);
    LEFT_FORWARD_SPEED  = 12000;
    RIGHT_FORWARD_SPEED = 12000;
    strcpy(display_line[0], "INTERCEPT ");
    display_changed = TRUE;
    if (ADC_Left_Detect >= 600 && ADC_Right_Detect >= 600) {
        Waitcount = 0;
        state = DETECTED;
    }
}

// Short pause after detecting black line
void detect_movement(void) {
    FlagWait = TRUE;
    wheel_movement(0);
    strcpy(display_line[0], "BLACK LINE ");
    display_changed = TRUE;
    if (Waitcount >= PAUSE) {
        state = SPIN;
        FlagWait = FALSE;
        Waitcount = 0;
    }
}

// Rotate in place looking for line
void spin_move(void) {
    strcpy(display_line[0], "SPINNING ");
    display_changed = TRUE;
    if (ADC_Left_Detect >= 800 && ADC_Right_Detect >= 800) {
        state = TRACKWAIT;
    } else {
        RIGHT_REVERSE_SPEED = SPINSPEED;
        LEFT_FORWARD_SPEED  = SPINSPEED;
    }
}

// Pause before tracking after spinning
void track_wait(void) {
    FlagWait = TRUE;
    strcpy(display_line[0], " Wait");
    display_changed = TRUE;
    wheel_movement(0);
    if (Waitcount >= PAUSE) {
        state = TRACK;
        FlagWait = FALSE;
        Waitcount = 0;
    }
}

// -----------------------------------------------------------------------------
// Black-Line Tracking Behavior
// -----------------------------------------------------------------------------

// Main black-line follow logic (alternate tracking approach)
void BL_Follow(void) {
    const double pauseSec = 7.5;
    const double durSec   = 10.0;

    if (Waitcount > pauseSec*20 && Waitcount < pauseSec*20 + durSec*20) {
        wheel_movement(0);
        strcpy(display_line[0], "CircleStop");
        display_changed = TRUE;
    } else {
        strcpy(display_line[0], " TRACKING ");
        display_changed = TRUE;
        wheel_movement(0);

        if (ADC_Left_Detect >= 800 && ADC_Right_Detect >= 800) {
            lost = 0;
            strcpy(display_line[0], " STRAIGHT ");
            display_changed = TRUE;
            RIGHT_FORWARD_SPEED = STRAIGHTMOVE;
            LEFT_FORWARD_SPEED  = STRAIGHTMOVE;
        } else if (ADC_Left_Detect < 800 && ADC_Right_Detect >= 800) {
            lost = 0;
            strcpy(display_line[0], "  RIGHT   ");
            display_changed = TRUE;
            LEFT_FORWARD_SPEED  = TURNSPEED;
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            DirectionTurn       = RIGHT;
        } else if (ADC_Right_Detect < 800 && ADC_Left_Detect >= 800) {
            lost = 0;
            strcpy(display_line[0], "   LEFT   ");
            display_changed = TRUE;
            RIGHT_FORWARD_SPEED = TURNSPEED;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            DirectionTurn       = LEFT;
        } else if (ADC_Left_Detect < 800 && ADC_Right_Detect < 800) {
            wheel_movement(0);
            lost = 1;
            if (lostCounter < 100) {
                strcpy(display_line[0], "   LOST   ");
                display_changed = TRUE;
                wheel_movement(6);
            } else {
                strcpy(display_line[0], " FWD LOST ");
                display_changed = TRUE;
                wheel_movement(5);
            }
        } else {
            lost = 0;
        }

        FlagSpinR = 1;
    }
}

// Black-line follow logic for tighter circle stopping and adjustments
void track_BL(void) {
    FlagWait = TRUE;
    double CirclePause = 3.5;
    double CircleDuration = 10.0;

    if ((Waitcount > CirclePause*20) && (Waitcount < CirclePause*20 + CircleDuration*20)) {
        wheel_movement(0);
        strcpy(display_line[0], "CircleStop");
        display_changed = TRUE;
    } else {
        strcpy(display_line[0], " BL Travel ");
        display_changed = TRUE;
        wheel_movement(0);

        if (ADC_Left_Detect >= black_adc && ADC_Right_Detect >= black_adc) {
            lost = 0;
            strcpy(display_line[0], " STRAIGHT ");
            strcpy(display_line[3], " BL Travel ");
            display_changed = TRUE;
            RIGHT_FORWARD_SPEED = STRAIGHTMOVE;
            LEFT_FORWARD_SPEED  = STRAIGHTMOVE;
        } else if (ADC_Left_Detect < black_adc && ADC_Right_Detect >= black_adc) {
            lost = 0;
            strcpy(display_line[0], "  RIGHT   ");
            strcpy(display_line[3], " BL Travel ");
            display_changed = TRUE;
            LEFT_FORWARD_SPEED  = TURNSPEED;
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            DirectionTurn       = RIGHT;
        } else if (ADC_Right_Detect < black_adc && ADC_Left_Detect >= black_adc) {
            lost = 0;
            strcpy(display_line[0], "   LEFT   ");
            strcpy(display_line[3], " BL Travel ");
            display_changed = TRUE;
            RIGHT_FORWARD_SPEED = TURNSPEED;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            DirectionTurn       = LEFT;
        } else if (ADC_Left_Detect < black_adc && ADC_Right_Detect < black_adc) {
            wheel_movement(0);
            lost = 1;
            if (lostCounter < 10) {
                strcpy(display_line[0], "   LOST   ");
                display_changed = TRUE;
                RIGHT_REVERSE_SPEED = SLOW_BACK;
                LEFT_REVERSE_SPEED  = SLOW_BACK;
            } else {
                strcpy(display_line[0], " FWD LOST ");
                display_changed = TRUE;
                wheel_movement(5);
            }
        } else {
            lost = 0;
        }

        FlagSpinR = 1;
    }
}

// -----------------------------------------------------------------------------
// Utility
// -----------------------------------------------------------------------------

// End current motion and stop
void end_state(void) {
    strcpy(display_line[0], " STOPPED ");
    display_changed = TRUE;
    wheel_movement(0);
    SpincountR = 0;
    state = WAIT;
}

// Turn off all wheel speeds
void Off_Case(void) {
    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED  = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED  = WHEEL_OFF;
}

