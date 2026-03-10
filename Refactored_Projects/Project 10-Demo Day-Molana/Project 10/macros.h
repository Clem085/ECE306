/*
 * macros.h
 *
 * Created on: Jan, 2025
 * Author: Molana Torabi
 *
 * Centralized project-wide macro definitions and constants.
 */

#ifndef MACROS_H_
#define MACROS_H_

// -----------------------------------------------------------------------------
// Basic Boolean and Reset
// -----------------------------------------------------------------------------
#define ALWAYS                  (1)
#define RESET_STATE             (0)

// -----------------------------------------------------------------------------
// LED and Test Probe Pin Masks
// -----------------------------------------------------------------------------
#define TRUE                    (0x01)

// -----------------------------------------------------------------------------
// Clock Configuration
// -----------------------------------------------------------------------------
#define MCLK_FREQ_MHZ           (8)
#define CLEAR_REGISTER          (0x0000)

// -----------------------------------------------------------------------------
// Timer B0 Compare Intervals
// -----------------------------------------------------------------------------
#define TB0CCR0_INTERVAL        (6250)
#define TB0CCR1_INTERVAL        (50000)
#define TB0CCR2_INTERVAL        (625)

// -----------------------------------------------------------------------------
// UART and Buffer Sizes
// -----------------------------------------------------------------------------
#define BEGINNING               (0)
#define SMALL_RING_SIZE         (16)
#define LARGE_RING_SIZE         (32)
#define SSID_SIZE               (10)

// -----------------------------------------------------------------------------
// PWM and Motor Speed Settings
// -----------------------------------------------------------------------------
// WHEEL_OFF is defined in ports.h
#define FASTRIGHT               (50000)
#define FASTLEFT                (30000)
#define SLOW                    (20000)
#define PERCENT_80              (45000)
#define TRUE_FWD_R              (35000)
#define TRUE_FWD_L              (35000)
#define TRUE_REV_R              (35000)
#define TRUE_REV_L              (35000)

// -----------------------------------------------------------------------------
// PWM Control Registers (Timer B3)
// -----------------------------------------------------------------------------
#define PWM_PERIOD              (TB3CCR0)
#define LCD_BACKLITE_DIMING     (TB3CCR1)

// -----------------------------------------------------------------------------
// FSM State Codes (Character Literals)
// -----------------------------------------------------------------------------
#define NONE                    ('N')
#define STRAIGHT                ('L')
#define STRAIGHTFW              ('F')
#define STRAIGHTBW              ('B')
#define SPINCOUNTERCLK          ('G')
#define PROJECTFIVE             ('P')
#define SPINCLK                 ('C')
#define EMPTY                   ('E')
#define WAIT                    ('W')
#define START                   ('S')
#define DETECTED                ('D')
#define SPIN                    ('O')
#define END                     ('E')
#define RUN                     ('R')
#define WAIT                    ('W')
#define START                   ('S')
#define DETECTED                ('D')
#define SPIN                    ('O')
#define TRACK                   ('T')
#define TRACKWAIT               ('K')
#define TURNSTOP                ('2')
#define TURNN                   ('5')
#define STRAIGHTL               ('!')
#define STRAIGHTSTOP            ('8')

// -----------------------------------------------------------------------------
// STATES ======================================================================
// STATEMACHINE
// -----------------------------------------------------------------------------
#define DETECTED                ('D')
#define SPIN                    ('O')
#define TRACK                   ('T')
#define TRACKWAIT               ('K')

#define CIRCLE                  ('C')
#define INTERCEPT               ('X')
#define IRCONF                  ('i')
#define SLOWRIGHT               ('s')
#define TRIANGLE                ('T')
// #define WAIT ('W')
#define START                   ('S')
// #define RUN ('R')
#define END                     ('E')
#define EXIT                    ('e')
#define FORWARDS                ('F')
#define DIRECTION               ('d')
#define CLKW                    ('K')
// #define COUNTERCLKW ('U')
#define IDLE                    ('I')
#define SEARCH                  ('Z')
#define ALIGN                   ('Y')
#define BACK                    ('B')
#define ARRIVED                 ('A')
#define WHEEL_COUNT_TIME        (10)
#define RIGHT_COUNT_TIME        (7)
#define LEFT_COUNT_TIME         (8)
#define TRAVEL_DISTANCE         (18)
#define WAITING2START           (50)
#define CIRCLE_TRAVEL_DISTANCE  (200)
#define COUNTERCLKW_RIGHT_COUNT_TIME (240)
#define COUNTERCLKW_LEFT_COUNT_TIME  (1)
#define CLKW_RIGHT_COUNT_TIME        (1)
#define CLKW_LEFT_COUNT_TIME         (270)
#define TRIANGLE_TURN_DISTANCE       (17)
#define TRITURN_RIGHT_COUNT_TIME     (350)
#define TRITURN_LEFT_COUNT_TIME      (0)
#define PRESSED                 (0)
#define RELEASED                (1)
#define NOT_OKAY                (0)
#define OKAY                    (1)
#define DEBOUNCE_RESTART        (0)
#define DEBOUNCE_TIME           (100)

#define WHEEL_PERIOD            (50005)
#define SMALL                   (15000)
#define NINETY                  (37515)
#define FOURFIVE                (28135)

// NEW DISTANCE SUFF
#define TRUE_FWD_R              (35000)
#define TRUE_FWD_L              (35000)

#define TRUE_REV_R              (35000)
#define TRUE_REV_L              (35000)

// -----------------------------------------------------------------------------
// Black Line Follow Durations (in 5 ms ticks)
// -----------------------------------------------------------------------------
#define FWD1_DURATION           (9)
#define FWD2_DURATION           (15)
#define FWD3_DURATION           (20)
#define BACK1_DURATION          (9)
#define BACK2_DURATION          (15)
#define S180_DURATION           (5)
#define LEFT1_DURATION_LEFT     (1)
#define LEFT1_DURATION_FWD      (5)
#define LEFT2_DURATION_LEFT     (9)
#define LEFT2_DURATION_FWD      (15)
#define RIGHT1_DURATION_RIGHT   (5)
#define RIGHT1_DURATION_FWD     (5)
#define RIGHT2_DURATION_RIGHT   (9)
#define RIGHT2_DURATION_FWD     (15)

// -----------------------------------------------------------------------------
// Backlight and ADC Thresholds
// -----------------------------------------------------------------------------
#define BLKSTARTL               (500)
#define BLKSTARTR               (500)
#define BLACKRSP                (500)
#define BLACKLSP                (500)
#define BLACKR                  (600)
#define BLACKL                  (600)
#define BLACKDETECTR            (500)
#define BLACKDETECTL            (500)

#define ONESEC                  (5)
#define MS_COUNT                (20)

// -----------------------------------------------------------------------------
// Constant Definitions
// -----------------------------------------------------------------------------
#define ALWAYS                  (1)
#define RESET_STATE             (0)


// Debugging and Testing
#define TEST_PROBE              (0x01)
#define TRUE                    (0x01)

// -----------------------------------------------------------------------------
// Port Register Aliases
// -----------------------------------------------------------------------------
#define P4PUD                   (P4OUT)
#define P2PUD                   (P2OUT)

// -----------------------------------------------------------------------------
// Timer Interrupt Vectors
// -----------------------------------------------------------------------------
#define TIMER_B0_0_VECTOR       (TIMER0_B0_VECTOR)
#define TIMER_B0_1_OVFL_VECTOR  (TIMER0_B1_VECTOR)

void SaveMeFets(void);                    // Fet protector
void IOTSTUFF(void);
void Clr_Display(void);
void clearDisplayAndWait(void);
void dispPrint(char *, char);
void DontKickMe(void);
void CasesForInterceptingBL(void);
void adc_line(char, char);
void Display_complete(void);
static void InitializeState(void);
static void InitializeHardware(void);
#endif /* MACROS_H_ */
