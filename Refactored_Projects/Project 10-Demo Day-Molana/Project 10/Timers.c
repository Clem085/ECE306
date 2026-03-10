/*
 * timers.c
 *
 * Created on: Jan, 2025
 * Author: Molana Torabi
 */

#include  "msp430.h"
#include  "functions.h"
#include  "LCD.h"
#include  "ports.h"
#include  "macros.h"
#include "strings.h"
#include "wheels.h"
#include "Timers.h"
#include "switches.h"

//------------------------------------------------------------------------------
//variable declarations
unsigned int display_count;
volatile unsigned char display_changed;
extern char display_line[4][11];
volatile unsigned char update_display;
volatile char one_time;
volatile unsigned int Time_Sequence;
unsigned int tmr_ms_count;

// Globals
volatile unsigned int Time_Sequence; // Tracks time sequence for system operations
volatile char one_time; // Flag for one-time operations
unsigned int counter_B0; // Counter for Timer B0
unsigned int delay_time; // Delay time for timing operations
extern unsigned int backlight_status; // Backlight status (external)
extern volatile unsigned char backlight_changed; // Flag for backlight change (external)
extern int Switch_Counter1; // Counter for switch presses (external)
extern volatile unsigned char update_display; // Flag to update the display (external)
extern volatile unsigned int backlight; // Backlight control (external)
extern volatile unsigned int debounce_statesw1 = 0; // Debounce state for SW1 (external)
extern volatile unsigned int debounce_statesw2 = 0; // Debounce state for SW2 (external)
extern volatile unsigned int count_debounce_SW1; // Debounce counter for SW1 (external)
extern volatile unsigned int count_debounce_SW2; // Debounce counter for SW2 (external)
unsigned int DimFlag = TRUE; // Flag for dimming the LCD backlight
unsigned int FlagSpinL; // Flag for left spin state
unsigned int FlagSpinR; // Flag for right spin state
unsigned int FlagWait; // Flag for wait state
unsigned int Blink_counter; // Counter for blinking operations

extern unsigned int SpincountL; // Counter for left spin duration (external)
extern unsigned int SpincountR; // Counter for right spin duration (external)
extern unsigned int WaitingCounter; // Counter for wait duration (external)

unsigned int Displaycount = 0; // Counter for display updates

extern char display_line[4][11]; // Buffer for LCD display lines (external)
extern char *display[4]; // Pointers to display lines (external)
extern volatile unsigned char display_changed; // Flag for display change (external)
extern volatile unsigned char update_display; // Flag to update the display (external)

unsigned char dec = ' '; // Thousands place for display
unsigned char one = ' '; // Ones place for display
unsigned char ten = ' '; // Tens place for display
unsigned char hun = ' '; // Hundreds place for display
unsigned int leaveFlag = 1; // Flag to control display updates
unsigned int display_count;
volatile unsigned char display_changed;
extern char display_line[4][11];
volatile unsigned char update_display;
volatile char one_time;
volatile unsigned int Time_Sequence;
unsigned int CCR0_counter;
unsigned int IotTime;
char transmit_state;
unsigned int initialize_done;
unsigned int RunTime;
unsigned int RunTime_flag;
extern volatile unsigned int count_debounce_SW1;
extern volatile unsigned int count_debounce_SW2;
extern unsigned int FlagSpinL;
extern unsigned int FlagSpinR;
extern unsigned int FlagWait;
unsigned int Blink_counter;

extern unsigned int SpincountL;
extern unsigned int SpincountR;
extern unsigned int Waitcount;
extern unsigned int ping;
unsigned int pingcount = 0;
extern unsigned int lostCounter;
extern unsigned int lostflg;
extern unsigned int SemiCircCounter;
extern unsigned int Motor;

// Initialize all timers
void Init_Timers(void)
{
    Init_Timer_B0(); // Initialize Timer B0
    Init_Timer_B1(); // Initialize Timer B1
    Init_Timer_B3(); // Initialize Timer B3
}

// Timer B0 initialization
void Init_Timer_B0(void)
{
    TB0CTL = TBSSEL__SMCLK;     // Set Timer B0 clock source to SMCLK
    TB0CTL = TBSSEL__SMCLK;    // Set Timer B0 clock source to SMCLK (redundant)
    TB0CTL |= TBCLR;            // Reset Timer B0 counter and clock divider
    TB0CTL |= MC__CONTINOUS;    // Set Timer B0 to continuous up mode
    TB0CTL |= ID__8;            // Divide clock by 8
    TB0EX0 = TBIDEX__8;         // Divide clock by an additional 8
    TB0CCR0 = TB0CCR0_INTERVAL; // Set CCR0 interval
    TB0CCTL0 |= CCIE;           // Enable CCR0 interrupt

    TB0CTL &= ~TBIE;  // Disable Timer B0 overflow interrupt
    TB0CTL &= ~TBIFG; // Clear Timer B0 overflow interrupt flag
}

// Timer B1 initialization (identical to Timer B0 initialization)
void Init_Timer_B1(void)
{
    TB0CTL = TBSSEL__SMCLK;     // Set Timer B0 clock source to SMCLK
    TB0CTL = TBSSEL__SMCLK;    // Set Timer B0 clock source to SMCLK (redundant)
    TB0CTL |= TBCLR;            // Reset Timer B0 counter and clock divider
    TB0CTL |= MC__CONTINOUS;    // Set Timer B0 to continuous up mode
    TB0CTL |= ID__8;            // Divide clock by 8
    TB0EX0 = TBIDEX__8;         // Divide clock by an additional 8
    TB0CCR0 = TB0CCR0_INTERVAL; // Set CCR0 interval
    TB0CCTL0 |= CCIE;           // Enable CCR0 interrupt

    TB0CTL &= ~TBIE;  // Disable Timer B0 overflow interrupt
    TB0CTL &= ~TBIFG; // Clear Timer B0 overflow interrupt flag
}

// Timer B3 initialization
void Init_Timer_B3(void)
{

    TB3CTL = TBSSEL__SMCLK; // Set Timer B3 clock source to SMCLK
    TB3CTL |= MC__UP;       // Set Timer B3 to up mode
    TB3CTL |= TBCLR;        // Clear Timer B3 counter

    PWM_PERIOD = WHEEL_PERIOD;         // Set PWM period

    TB3CCTL1 = OUTMOD_7;               // Set CCR1 output mode to reset/set
    LCD_BACKLITE_DIMING = PERCENT_80;  // Set LCD backlight duty cycle to 80%

    TB3CCTL2 = OUTMOD_7;               // Set CCR2 output mode to reset/set
    RIGHT_FORWARD_SPEED = WHEEL_OFF;   // Set right forward wheel speed to off

    TB3CCTL3 = OUTMOD_7;               // Set CCR3 output mode to reset/set
    RIGHT_REVERSE_SPEED = WHEEL_OFF;   // Set right reverse wheel speed to off

    TB3CCTL4 = OUTMOD_7;               // Set CCR4 output mode to reset/set
    LEFT_FORWARD_SPEED = WHEEL_OFF;    // Set left forward wheel speed to off

    TB3CCTL5 = OUTMOD_7;               // Set CCR5 output mode to reset/set
    LEFT_REVERSE_SPEED = WHEEL_OFF;    // Set left reverse wheel speed to off
    //-----------------------------------------------------------------------------
}

// Timer B1 ISR (Debounce Timer)
#pragma vector=TIMER0_B1_VECTOR
__interrupt void TIMER0_B1_ISR(void)
{
    switch (__even_in_range(TB0IV, 14))
    {
    case 0:
        break;                    // No interrupt
    case 2:                           // CCR1 Used for SW1 Debounce
        count_debounce_SW1++; // Increment SW1 debounce counter
        if (count_debounce_SW1 >= DEBOUNCE_TIME)
        {
            count_debounce_SW1 = 0; // Reset SW1 debounce counter
            TB0CCTL1 &= ~CCIE; // Disable CCR1 interrupt
            P4IFG &= ~SW1; // Clear SW1 interrupt flag
            P4IE |= SW1; // Re-enable SW1 interrupt
            TB0CCTL0 |= CCIE; // Enable CCR0 interrupt
        }
        break;

    case 4:                           // CCR2 Used for SW2 Debounce
        count_debounce_SW2++; // Increment SW2 debounce counter
        if (count_debounce_SW2 >= DEBOUNCE_TIME)
        {
            count_debounce_SW2 = 0; // Reset SW2 debounce counter
            TB0CCTL2 &= ~CCIE; // Disable CCR2 interrupt
            P2IFG &= ~SW2; // Clear SW2 interrupt flag
            P2IE |= SW2; // Re-enable SW2 interrupt
            TB0CCTL0 |= CCIE; // Enable CCR0 interrupt
        }
        break;

    case 14:               // Overflow available for greater than 1 second timer
        break;
    default:
        break;
    }
}
#pragma vector = TIMER0_B0_VECTOR
__interrupt void Timer0_B0_ISR(void)
{
    //==============================================================================
    // TimerB0 0 Interrupt Handler - Fires every 50ms
    //------------------------------------------------------------------------------
    // This ISR handles:
    //  - Display refresh timing
    //  - IOT initialization timing
    //  - Lost connection feedback
    //  - Runtime measurement and flagging
    //  - Spin and wait FSM timers
    //  - Motor safety/timeout tracking
    //==============================================================================

    // ---- Display Refresh Control (every 250ms) ----
    if (display_count++ == 4)  // 4 * 50ms = 200ms (or 250ms if TB0CCR0_INTERVAL = 62.5ms)
    {
        display_count = 0;
        update_display = TRUE;     // Flag LCD update
        CCR0_counter += 1;         // Custom counter (for general timing)
        IotTime++;             // Track total time since IOT was enabled
    }

    // ---- Ping LED Toggle (used to indicate ongoing loop, every 5s) ----
    if (pingcount++ == 100)       // 100 * 50ms = 5 seconds
    {
        ping = !ping;             // Toggle "ping" state variable (used for status signaling)
        pingcount = 0;
//        P1OUT ^= RED_LED;       // Optional: blink red LED every 5s
    }

    // ---- Lost Device Condition Handling ----
    if (lostflg)
    {
        lostCounter++;            // Increment timer while lost condition is active
        P1OUT |= RED_LED;         // Turn on RED LED to indicate error/lost
    }
    else
    {
        lostCounter = 0;          // Reset counter when device is no longer lost
    }

    // ---- Runtime Command Execution Timer ----
    if (RunTime_flag)
    {
        P6OUT ^= GRN_LED;         // Blink green LED while timing
        RunTime++;               // Track how long the command has been running
    }

    // ---- Right Spin Mode Timing (e.g., for searching) ----
    if (FlagSpinR == TRUE)
    {
        SpincountR++;             // Keep time while right spin flag is active
    }

    // ---- General Wait State Timer ----
    if (FlagWait == TRUE)
    {
        Waitcount++;              // Count how long we've been in a wait condition
    }

    // ---- Arch Movement Timeout Counter (prevent overflow) ----
    if (SemiCircCounter++ > 65534)
    {
        SemiCircCounter = 0;         // Reset after hitting max to avoid overflow
    }

    // ---- Redundant Wait Counter (can be removed if confirmed unnecessary) ----
    if (FlagWait == TRUE)         // Duplicate check – possibly unintentional
    {
        Waitcount++;              // Already counted above – redundant
    }

    // ---- Motor Drain Monitoring (prevent overflow) ----
    if (Motor++ > 65534)
    {
        Motor = 0;           // Reset motor drain counter to avoid wrapping
    }

    // ---- Schedule Next Interrupt ----
    TB0CCR0 += TB0CCR0_INTERVAL;  // Load next compare match value
}
