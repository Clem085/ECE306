#include "msp430.h"
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"
#include "wheels.h"

// Global state variables
extern volatile unsigned char display_changed;
extern unsigned int InitCommandState;
extern unsigned int movement;
extern unsigned int RunTime;
extern unsigned int Set_Time;

unsigned int Last_Time_Sequence;
unsigned int cycle_time;
unsigned int time_change;
char         chosen_direction;
char         change;
unsigned int following;
unsigned int state;
unsigned int event;

// Forward declarations
void wait_case(void);
void start_case(void);
void run_case(void);
void end_case(void);
void Wheels_Stop(void);
void Wheels_Forward(void);

// Run_Straight: simple FSM for straight-line motion
void Run_Straight(void) {
    switch (state) {
        case WAIT:  wait_case();  break;
        case START: start_case(); break;
        case RUN:   run_case();   break;
        case END:   end_case();   break;
        default:               break;
    }
}

// end_case: stop motion and reset FSM
void end_case(void) {
    Wheels_Stop();
    state = WAIT;
    event = NONE;
}

// BlackLineStateMachine: FSM for line-following
void BlackLineStateMachine(void) {
    following = 1;
    switch (state) {
        case WAIT:
            Off_Case();
            state = START;
            break;
        case START:
            start_movement();
            break;
        case DETECTED:
            detect_movement();
            break;
        case SPIN:
            spinning_movement();
            break;
        case TRACKWAIT:
            track_wait();
            break;
        case TRACK:
            BlackLineFollowFunc();
            break;
        default:
            break;
    }
}

// CasesForInterceptingBL: pre-line movement patterns
void CasesForInterceptingBL(void) {
    switch (Set_Time) {
        case '0':
            if (InitCommandState == 0) {
                InitCommandState++;
                clearDisplayAndWait();
            } else {
                Set_Time = 'I';
            }
            break;

        case '1': case '2': case '3': case '4': case '5': {
            unsigned int forwardMove = (Set_Time < '3');
            unsigned int duration = (Set_Time == '1') ? FWD1_DURATION :
                                    (Set_Time == '2') ? FWD2_DURATION :
                                    (Set_Time == '3') ? BACK1_DURATION : BACK2_DURATION;
            if (forwardMove) new_forward(); else new_backward();
            dispPrint(forwardMove ? "FWD" : "BACK", '1');
            display_changed = TRUE;
            if (RunTime > duration) {
                movement = 0;
                handleMotionComplete();
            }
            break;
        }

        case '6': case '7': case '8': case '9': {
            unsigned int dur1 = (Set_Time == '6') ? LEFT1_DURATION_LEFT  :
                                (Set_Time == '7') ? LEFT2_DURATION_LEFT  :
                                (Set_Time == '8') ? RIGHT1_DURATION_RIGHT : RIGHT2_DURATION_RIGHT;
            unsigned int dur2 = (Set_Time == '6') ? LEFT1_DURATION_FWD   :
                                (Set_Time == '7') ? LEFT2_DURATION_FWD   :
                                (Set_Time == '8') ? RIGHT1_DURATION_FWD  : RIGHT2_DURATION_FWD;
            if (InitCommandState == 0) {
                (Set_Time < '8' ? new_left() : new_right());
                dispPrint("TURN", '1');
                display_changed = TRUE;
                if (RunTime > dur1) {
                    motor_off(); movement = 0;
                    InitCommandState++; RunTime = 0;
                }
            } else {
                new_forward();
                dispPrint("FWD", '1');
                display_changed = TRUE;
                if (RunTime > dur2) {
                    movement = 0;
                    handleMotionComplete();
                }
            }
            break;
        }

        case 'I':
            BlackLineStateMachine();
            break;

        default:
            break;
    }
}
