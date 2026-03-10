/*
 * wheels.h
 *
 * Created on: Jan, 2025
 * Author: Molana Torabi
 *
 * Description: Header file for wheel control and movement constants.
 * Defines constants for wheel timing, movement directions, and motor speeds.
 */

#define WHEELS_H_

#define WHEEL_COUNT_TIME (10)
#define RIGHT_COUNT_TIME (7)
#define LEFT_COUNT_TIME (8)
#define WAITING2START (50)
#define ONESEC (5)


#define NONE ('N')


#define RIGHT (1)
#define LEFT (0)


#define PAUSE (20) // originally 20
#define FORWARDSPEED (13000)
#define SPINSPEED (15000)
#define TURNSPEED (13000)
#define SPEED1 (10000)
#define STRAIGHTMOVE (13000)

#define RIGHTARCHFWD (30500) //26000
#define LEFTARCHFWD (30500)  //20000


#define SEMICIRRRT (32000)
#define SEMICIRRLT (20000)
#define SEMICIRCLEDIST (95)


#define RSLOWCIRCLE (35000) // 35000
#define LSLOWCIRCLE (35000) // 25000

#define TWOMIN (2400)

#define MAX_SPEED_RIGHT (29500) // was 49000
#define MAX_SPEED_LEFT (30000) // was 50000

void motor_off(void);
void Off_Case(void);
void Wheels_Stop(void);
void new_backward(void);
void new_forward(void);
void reverse_off(void);
void forward_off(void);
void reverse_on(void);
void forward_on(void);

void right_off(void);
void left_off(void);
void right_on(void);
void left_on(void);
void new_left(void);
void new_right(void);

void start_movement(void);
void detect_movement(void);
void spinning_movement(void);
void track_wait(void); 
void BlackLineFollowFunc(void);
void semicirclert(void);
void handleMotionComplete(void);

void move_test(int);
void LeftMove(void);
void RightMove(void);


