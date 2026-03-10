/*
 * wheels.c
 *
 * Refactored wheel control and line-follow routines with required globals.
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

// External LCD buffer and flags
extern char display_line[4][11];
extern char *display[4];
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;

// External ADC sensor values
extern volatile unsigned int ADC_Left_Detect;
extern volatile unsigned int ADC_Right_Detect;

// External control flags and runtime counters
extern unsigned int FlagSpinR;
extern unsigned int FlagWait;
extern unsigned int RunTime;
extern volatile char commanding_send;
extern unsigned int RunTime_flag;
extern unsigned int movement;

// Globals referenced by other modules
unsigned int Waitcount      = 0;  // Timer pause counter
unsigned int SpincountR     = 0;  // Right wheel spin counter
unsigned int lostCounter    = 0;  // Lost-line duration counter
unsigned int lostflg        = 0;  // Line-lost flag
unsigned int DirectionTurn  = 0;  // Last turn direction

// FSM state
unsigned int state;

// Stop all wheel movement
void motor_off(void) {
    LEFT_FORWARD_SPEED  = WHEEL_OFF;
    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED  = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
}

// Move forward
void FwdMove(void) {
    RIGHT_FORWARD_SPEED = FASTRIGHT;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED  = FASTLEFT;
    LEFT_REVERSE_SPEED  = WHEEL_OFF;
}

// Move backward
void RevMove(void) {
    LCD_BACKLITE_DIMING = PERCENT_80;
    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = FASTRIGHT;
    LEFT_FORWARD_SPEED  = WHEEL_OFF;
    LEFT_REVERSE_SPEED  = FASTLEFT;
}

// Pivot right
void RightMove(void) {
    RIGHT_FORWARD_SPEED = FAST;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED  = WHEEL_OFF;
    LEFT_REVERSE_SPEED  = WHEEL_OFF;
}

// Pivot left
void LeftMove(void) {
    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED  = FAST;
    LEFT_REVERSE_SPEED  = WHEEL_OFF;
}

// Hardware stop
void Wheels_Stop(void) {
    P6OUT &= ~L_FORWARD;
    P6OUT &= ~R_FORWARD;
    P6OUT &= ~L_REVERSE;
    P6OUT &= ~R_REVERSE;
}

// Begin intercept toward black line
void start_movement(void) {
    Off_Case();
    LEFT_FORWARD_SPEED  = 12000;
    RIGHT_FORWARD_SPEED = 12000;
    strcpy(display_line[0], "INTERCEPT ");
    display_changed = TRUE;
    if (ADC_Left_Detect >= 600 && ADC_Right_Detect >= 600) {
        Waitcount = 0;
        state = DETECTED;
    }
}

// Handle detection pause
void detect_movement(void) {
    FlagWait = TRUE;
    motor_off();
    strcpy(display_line[0], "BLACK LINE ");
    display_changed = TRUE;
    if (Waitcount >= PAUSE) {
        state = SPIN;
        FlagWait = FALSE;
        Waitcount = 0;
    }
}

// Spin in place until line found
void spinning_movement(void) {
    strcpy(display_line[0], "SPINNING ");
    display_changed = TRUE;
    if (ADC_Left_Detect >= 800 && ADC_Right_Detect >= 800) {
        state = TRACKWAIT;
    } else {
        RIGHT_REVERSE_SPEED = SPINSPEED;
        LEFT_FORWARD_SPEED  = SPINSPEED;
    }
}

// Pause before tracking
void track_wait(void) {
    FlagWait = TRUE;
    strcpy(display_line[0], " Wait");
    display_changed = TRUE;
    motor_off();
    if (Waitcount >= PAUSE) {
        state = TRACK;
        FlagWait = FALSE;
        Waitcount = 0;
    }
}

// Semi-circle turn
void semicirclert(void) {
    strcpy(display_line[0], "SEMICIRCLE");
    display_changed = TRUE;
    FlagWait = TRUE;
    LEFT_FORWARD_SPEED  = SEMICIRRLT;
    RIGHT_FORWARD_SPEED = SEMICIRRRT;
    if (Waitcount >= SEMICIRCLEDIST) {
        FlagWait = FALSE;
        Waitcount = 0;
        RunTime_flag = 0;
        motor_off();
        RunTime = 0;
        commanding_send = WAIT;
        movement = 0;
    }
}

// Main line-follow logic
void BlackLineFollowFunc(void) {
    const double pauseSec = 7.5;
    const double durSec   = 10.0;
    if (Waitcount > pauseSec*20 && Waitcount < pauseSec*20 + durSec*20) {
        motor_off();
        strcpy(display[0], "CircleStop");
        display_changed = TRUE;
    } else {
        strcpy(display_line[0], " TRACKING ");
        display_changed = TRUE;
        motor_off();
        if (ADC_Left_Detect >= 800 && ADC_Right_Detect >= 800) {
            lostflg = 0;
            strcpy(display_line[0], " STRAIGHT ");
            display_changed = TRUE;
            RIGHT_FORWARD_SPEED = STRAIGHTMOVE;
            LEFT_FORWARD_SPEED  = STRAIGHTMOVE;
        } else if (ADC_Left_Detect < 800 && ADC_Right_Detect >= 800) {
            lostflg = 0;
            strcpy(display_line[0], "  RIGHT   ");
            display_changed = TRUE;
            LEFT_FORWARD_SPEED  = TURNSPEED;
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            DirectionTurn       = RIGHT;
        } else if (ADC_Right_Detect < 800 && ADC_Left_Detect >= 800) {
            lostflg = 0;
            strcpy(display_line[0], "   LEFT   ");
            display_changed = TRUE;
            RIGHT_FORWARD_SPEED = TURNSPEED;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            DirectionTurn       = LEFT;
        } else if (ADC_Left_Detect < 800 && ADC_Right_Detect < 800) {
            motor_off();
            lostflg = 1;
            if (lostCounter < 100) {
                strcpy(display_line[0], "   LOST   ");
                display_changed = TRUE;
                new_backward();
            } else {
                strcpy(display_line[0], " FWD LOST ");
                display_changed = TRUE;
                new_forward();
            }
        } else {
            lostflg = 0;
        }
        FlagSpinR = 1;
    }
}

// End motion state
void end_state(void) {
    strcpy(display_line[0], " STOPPED ");
    update_display = TRUE;
    display_changed = TRUE;
    Off_Case();
    SpincountR = 0;
    state = WAIT;
}

// Utility: stop both directions
void Off_Case(void) {
    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED  = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED  = WHEEL_OFF;
}

// Direction helpers
void new_forward(void)  { reverse_off(); forward_on(); }
void new_backward(void) { forward_off(); reverse_on(); }
void new_left(void)     { right_off(); left_on(); }
void new_right(void)    { left_off(); right_on(); }

void forward_on(void)  { RIGHT_FORWARD_SPEED = TRUE_FWD_R; LEFT_FORWARD_SPEED  = TRUE_FWD_L; }
void forward_off(void) { RIGHT_FORWARD_SPEED = WHEEL_OFF;   LEFT_FORWARD_SPEED  = WHEEL_OFF; }
void reverse_on(void)  { RIGHT_REVERSE_SPEED = TRUE_REV_R; LEFT_REVERSE_SPEED  = TRUE_REV_L; }
void reverse_off(void) { RIGHT_REVERSE_SPEED = WHEEL_OFF;   LEFT_REVERSE_SPEED  = WHEEL_OFF; }
void left_on(void)     { RIGHT_REVERSE_SPEED = TRUE_REV_R; LEFT_FORWARD_SPEED  = TRUE_REV_L; }
void left_off(void)    { RIGHT_REVERSE_SPEED = WHEEL_OFF;   LEFT_FORWARD_SPEED  = WHEEL_OFF; }
void right_on(void)    { RIGHT_FORWARD_SPEED = TRUE_REV_R; LEFT_REVERSE_SPEED  = TRUE_REV_L; }
void right_off(void)   { RIGHT_FORWARD_SPEED = WHEEL_OFF;   LEFT_REVERSE_SPEED  = WHEEL_OFF; }

// Dual-off for safety
void motorsOFF(void)   { forward_off(); reverse_off(); }

// FET protection
void SaveMeFets(void) {
    if ((RIGHT_FORWARD_SPEED && RIGHT_REVERSE_SPEED) ||
        (LEFT_FORWARD_SPEED  && LEFT_REVERSE_SPEED)) {
        P1OUT |= RED_LED;
        motorsOFF();
        display_changed = TRUE;
    }
}

// Simple movement test
void move_test(int direction) {
    switch (direction) {
        case 0: motor_off(); break;
        case 1:
            RIGHT_FORWARD_SPEED = MAX_SPEED_RIGHT;
            RIGHT_REVERSE_SPEED = WHEEL_OFF;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            LEFT_REVERSE_SPEED  = WHEEL_OFF;
            break;
        case 2:
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            RIGHT_REVERSE_SPEED = MAX_SPEED_RIGHT;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            LEFT_REVERSE_SPEED  = WHEEL_OFF;
            break;
        case 3:
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            RIGHT_REVERSE_SPEED = WHEEL_OFF;
            LEFT_FORWARD_SPEED  = MAX_SPEED_LEFT;
            LEFT_REVERSE_SPEED  = WHEEL_OFF;
            break;
        case 4:
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            RIGHT_REVERSE_SPEED = WHEEL_OFF;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            LEFT_REVERSE_SPEED  = MAX_SPEED_LEFT;
            break;
        case 5:
            RIGHT_FORWARD_SPEED = MAX_SPEED_RIGHT;
            RIGHT_REVERSE_SPEED = WHEEL_OFF;
            LEFT_FORWARD_SPEED  = MAX_SPEED_LEFT;
            LEFT_REVERSE_SPEED  = WHEEL_OFF;
            break;
        case 6:
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            RIGHT_REVERSE_SPEED = MAX_SPEED_RIGHT;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            LEFT_REVERSE_SPEED  = MAX_SPEED_LEFT;
            break;
        case 7:
            RIGHT_FORWARD_SPEED = MAX_SPEED_RIGHT;
            RIGHT_REVERSE_SPEED = WHEEL_OFF;
            LEFT_FORWARD_SPEED  = WHEEL_OFF;
            LEFT_REVERSE_SPEED  = MAX_SPEED_LEFT;
            break;
        case 8:
            RIGHT_FORWARD_SPEED = WHEEL_OFF;
            RIGHT_REVERSE_SPEED = MAX_SPEED_RIGHT;
            LEFT_FORWARD_SPEED  = MAX_SPEED_LEFT;
            LEFT_REVERSE_SPEED  = WHEEL_OFF;
            break;
        default:
            break;
    }
}
