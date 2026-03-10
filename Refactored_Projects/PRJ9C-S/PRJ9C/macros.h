// IOT.h
#ifndef IOT_H
#define IOT_H

// -----------------------------------------------------------------------------
// Basic Constants
// -----------------------------------------------------------------------------
#define ALWAYS                  (1)
#define RESET_STATE             (0)
#define RED_LED                 (0x01) // RED LED 0
#define GRN_LED                 (0x40) // GREEN LED 1
#define TEST_PROBE              (0x01) // TEST PROBE 0
#define TRUE                    (0x01)

// -----------------------------------------------------------------------------
// Button Debouncing and Status
// -----------------------------------------------------------------------------
#define NOT_OKAY                (0)
#define OKAY                    (1)
#define DEBOUNCE_TIME           (10000)
#define DEBOUNCE_RESTART        (0)
#define PRESSED                 (0)
#define RELEASED                (1)

// -----------------------------------------------------------------------------
// Pull-Up Definitions
// -----------------------------------------------------------------------------
#define P4PUD                   (P4OUT)
#define P2PUD                   (P2OUT)

// -----------------------------------------------------------------------------
// Timer Intervals
// -----------------------------------------------------------------------------
#define TB0CCR0_INTERVAL        (25000) // 50 ms
#define TB0CCR1_INTERVAL        (25000) // 50 ms
#define TB0CCR2_INTERVAL        (25000) // 50 ms

// -----------------------------------------------------------------------------
// Time Durations
// -----------------------------------------------------------------------------
#define TWO_SEC                 (25000000)
#define FIVE_SEC                (2000000)

// -----------------------------------------------------------------------------
// Clock Dividers (IDs)
// -----------------------------------------------------------------------------
#define ID_1                    (0x0040) /* /2 */
#define ID_2                    (0x0080) /* /4 */
#define ID_3                    (0x00c0) /* /8 */
#define ID__2                   (0x0040) /* /2 */
#define ID__4                   (0x0080) /* /4 */
#define ID__8                   (0x00c0) /* /8 */

// -----------------------------------------------------------------------------
// Timer B Divider Expansion (TBIDEX)
// -----------------------------------------------------------------------------
#define TBIDEX_0                (0x0000) /* Divide by 1 */
#define TBIDEX_1                (0x0001) /* Divide by 2 */
#define TBIDEX_2                (0x0002) /* Divide by 3 */
#define TBIDEX_3                (0x0003) /* Divide by 4 */
#define TBIDEX_4                (0x0004) /* Divide by 5 */
#define TBIDEX_5                (0x0005) /* Divide by 6 */
#define TBIDEX_6                (0x0006) /* Divide by 7 */
#define TBIDEX_7                (0x0007) /* Divide by 8 */
#define TBIDEX__1               (0x0000) /* Divide by 1 */
#define TBIDEX__2               (0x0001) /* Divide by 2 */
#define TBIDEX__3               (0x0002) /* Divide by 3 */
#define TBIDEX__4               (0x0003) /* Divide by 4 */
#define TBIDEX__5               (0x0004) /* Divide by 5 */
#define TBIDEX__6               (0x0005) /* Divide by 6 */
#define TBIDEX__7               (0x0006) /* Divide by 7 */
#define TBIDEX__8               (0x0007) /* Divide by 8 */

// -----------------------------------------------------------------------------
// Miscellaneous Timing
// -----------------------------------------------------------------------------
#define FIFTY_MS_COUNT          (10)
#define TWO_MS_COUNT            (2)

// -----------------------------------------------------------------------------
// Time Sequences
// -----------------------------------------------------------------------------
#define Time_Sequence_Rate      (50) // 50 milliseconds
#define S1250                   (1250/Time_Sequence_Rate) // 1.25 seconds
#define S1000                   (1000/Time_Sequence_Rate) // 1 second
#define S750                    (750/Time_Sequence_Rate)  // 0.75 seconds
#define S500                    (500/Time_Sequence_Rate)  // 0.5 seconds
#define S250                    (250/Time_Sequence_Rate)  // 0.25 seconds
#define S0250                   (25000)                  // 25 milliseconds

// -----------------------------------------------------------------------------
// Probes and PWM
// -----------------------------------------------------------------------------
#define CHANGE_PROBE            (P3OUT ^ TEST_PROBE)
#define PWM_PERIOD              (TB3CCR0)
#define LCD_BACKLITE_DIMING     (TB3CCR1)

// -----------------------------------------------------------------------------
// Motor Speed Settings
// -----------------------------------------------------------------------------
#define SLOW                    (35000)
#define SLOWER                  (15000)
#define FAST                    (50000)
#define SPEED                   (15000)
#define PERCENT_100             (50000)
#define PERCENT_80              (45000)

// -----------------------------------------------------------------------------
// Start Delay
// -----------------------------------------------------------------------------
#define WAITINGTOSTART          (20)

// -----------------------------------------------------------------------------
// Basic Values
// -----------------------------------------------------------------------------
#define BR2                     (2)
#define BR1                     (1)
#define LF                      (0x0A)
#define Switch1                 (1)
#define Switch2                 (2)
#define YES                     (1)

// -----------------------------------------------------------------------------
// Communication States
// -----------------------------------------------------------------------------
#define WAITING                 ('g')
#define RECEIVED                ('Y')
#define TRANSMIT                ('Z')

// -----------------------------------------------------------------------------
// Movement Directions
// -----------------------------------------------------------------------------
#define RIGHT                   (1)
#define LEFT                    (0)

// -----------------------------------------------------------------------------
// Movement Speeds
// -----------------------------------------------------------------------------
#define PAUSE                   (20)
#define FORWARDSPEED            (12000)
#define SPINSPEED               (20000)
#define TURNSPEED               (10000)
#define SLOW_BACK               (11000)
#define SPEED1                  (10000)
#define STRAIGHTMOVE            (15000)

#define RIGHTRECTFWD            (20000)
#define LEFTRECTFWD             (20000)

#define RSLOWCIRCLE             (35000)
#define RSLOWERCIRCLE           (25000)
#define LSLOWCIRCLE             (25000)

// -----------------------------------------------------------------------------
// Time Durations
// -----------------------------------------------------------------------------
#define TWOMIN                  (2400)
#define MAX_SPEED               (50000)

// -----------------------------------------------------------------------------
// Wheel and Travel Definitions
// -----------------------------------------------------------------------------
#define WHEEL_PERIOD            (50005)
#define SMALL                   (15000)
#define NINETY                  (37515)
#define FOURFIVE                (28135)
#define FASTRIGHT               (50000)
#define FASTLEFT                (30000)

// -----------------------------------------------------------------------------
// True Forward and Reverse Settings
// -----------------------------------------------------------------------------
#define TRUE_FWD_R              (35000)
#define TRUE_FWD_L              (35000)
#define TRUE_REV_R              (35000)
#define TRUE_REV_L              (35000)

// -----------------------------------------------------------------------------
// Black Line Follow State Durations
// -----------------------------------------------------------------------------
#define FWD1_DURATION           (5)
#define FWD2_DURATION           (9)
#define FWD3_DURATION           (20)
#define BACK1_DURATION          (5)
#define BACK2_DURATION          (20)
#define S180_DURATION           (5)
#define LEFT1_DURATION_LEFT     (5)
#define LEFT1_DURATION_FWD      (5)
#define LEFT2_DURATION_LEFT     (9)
#define LEFT2_DURATION_FWD      (9)
#define RIGHT1_DURATION_RIGHT   (5)
#define RIGHT1_DURATION_FWD     (5)
#define RIGHT2_DURATION_RIGHT   (9)
#define RIGHT2_DURATION_FWD     (9)
#define black_adc               (500)

// -----------------------------------------------------------------------------
// Command Limits
// -----------------------------------------------------------------------------
#define MAX_CMD_LEN             (16)

// -----------------------------------------------------------------------------
// State Machine States
// -----------------------------------------------------------------------------
#define DETECTED                ('D')
#define SPIN                    ('O')
#define TRACK                   ('T')
#define TRACKWAIT               ('K')
#define CIRCLE                  ('C')
#define INTERCEPT               ('X')
#define SLOWRIGHT               ('s')
#define TRIANGLE                ('T')
#define WAIT                    ('W')
#define START                   ('S')
#define LF_BOARD                ('a')
#define RUN                     ('R')
#define END                     ('E')
#define EXIT                    ('e')
// #define FORWARDS                ('F')
#define DIRECTION               ('d')
#define CLKW                    ('K')
#define COUNTERCLKW             ('U')
#define IDLE                    ('I')
#define SEARCH                  ('Z')
#define ALIGN                   ('Y')
// #define BACK                    ('B')
#define ARRIVED                 ('A')

// -----------------------------------------------------------------------------
// Wheel Counts and Turn Timing
// -----------------------------------------------------------------------------
#define WHEEL_COUNT_TIME              (10)
#define RIGHT_COUNT_TIME              (7)
#define LEFT_COUNT_TIME               (8)
#define TRAVEL_DISTANCE               (18)
#define WAITING2START                 (50)
#define CIRCLE_TRAVEL_DISTANCE        (200)
#define COUNTERCLKW_RIGHT_COUNT_TIME  (240)
#define COUNTERCLKW_LEFT_COUNT_TIME   (1)
#define CLKW_RIGHT_COUNT_TIME         (1)
#define CLKW_LEFT_COUNT_TIME          (270)
#define TRIANGLE_TURN_DISTANCE        (17)
#define TRITURN_RIGHT_COUNT_TIME      (350)
#define TRITURN_LEFT_COUNT_TIME       (0)

// -----------------------------------------------------------------------------
// Duplicated Definitions (from earlier)
// -----------------------------------------------------------------------------
#define PRESSED                       (0)
#define RELEASED                      (1)
#define NOT_OKAY                      (0)
#define OKAY                          (1)
#define DEBOUNCE_RESTART              (0)

#endif // IOT_H
