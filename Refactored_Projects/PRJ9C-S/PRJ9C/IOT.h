// IOT.h
#ifndef IOT_H
#define IOT_H

// -----------------------------------------------------------------------------
// Globals driving the IOT switcher
// -----------------------------------------------------------------------------
volatile unsigned int iot_done;         // Flag indicating if IoT initialization is done
volatile unsigned int iot_boot;         // IoT boot-up counter
unsigned int          start_init;       // Current initialization step
unsigned int          sp;               // General-purpose index/counter
unsigned int          res_itr;          // Response buffer iterator
unsigned int          indx_tx;          // Transmit buffer index
unsigned int          command4_flag;    // Flag for fourth command detection

// -----------------------------------------------------------------------------
// Timing & run-control
// -----------------------------------------------------------------------------
unsigned int          movement;         // Movement in progress flag
unsigned int          run_time;         // Runtime counter
unsigned int          run_time_flag;    // Run time active flag
unsigned int          setTime;          // Desired move time
volatile char         commanding_send;  // Command to execute
unsigned int          init_cmd_state;   // Initial black-line command state
unsigned int          state;            // Black-line state machine state
unsigned int          SemiCircCounter;  // Semicircle tracking counter
unsigned int          FlagWait;         // Wait flag for black-line
extern unsigned int   Waitcount;        // External wait counter

// -----------------------------------------------------------------------------
// Shapes & black-line hook
// -----------------------------------------------------------------------------
void initialMovementBL(void);           // Handles initial black-line movement setup
void test_ping(void);                   // Pings a website to verify connection

// -----------------------------------------------------------------------------
// Black-line subroutines
// -----------------------------------------------------------------------------
void start_movement(void);              // Start following black-line
void detect_movement(void);             // Handle black-line detection
void spin_move(void);           // Handle spin actions
void track_wait(void);                  // Wait while tracking
void track_BL(void);           // Continue tracking line

// -----------------------------------------------------------------------------
// Declared here (internal counters)
// -----------------------------------------------------------------------------
char                  pad;              // Temporary storage, often for pad commands
unsigned int          LF_BOARD_counter; // Counter for black-line follow movement
unsigned int          LF_BOARD_Next;    // Next black-line state
unsigned int          LF_BOARD_state;   // Current black-line substate
unsigned int          nextState;        // Next planned state
unsigned int          motorDrain;       // Motor runtime drain timer
unsigned int          direction;        // Direction control for movements

// -----------------------------------------------------------------------------
// Sensors (from adc.c)
// -----------------------------------------------------------------------------
extern unsigned int adc_char[];          // ADC characters array
extern unsigned int ADC_Left_Detect;     // Left IR sensor value
extern unsigned int ADC_Right_Detect;    // Right IR sensor value

// -----------------------------------------------------------------------------
// Extras
// -----------------------------------------------------------------------------
char process_buffer[25];                 // Buffer for processing text
unsigned int following;                  // Following line flag
volatile char IOT_Ring_Rx[32];            // IoT UART incoming ring buffer
volatile char iot_buffer[32];             // IoT general purpose buffer
unsigned int command4_flag;               // Duplicate (possibly error - already declared above)
char transmit_state;                      // Transmission state tracker
unsigned int ssid_index;                  // SSID index for parsing
unsigned int ip_index1;                   // IP Address line 1 index
unsigned int ip_index2;                   // IP Address line 2 index
unsigned int ssid_record_flag;             // SSID record flag
unsigned int ip_record_flag;               // IP record flag
unsigned int period_record;                // Record period timing
unsigned int group1_flag;                  // Group 1 check flag
unsigned int group2_flag;                  // Group 2 check flag
unsigned int ping;                         // Ping trigger flag
unsigned int prevping;                     // Last ping state

// -----------------------------------------------------------------------------
// Display and Screen
// -----------------------------------------------------------------------------
extern unsigned int displayclr;            // Display clear flag
extern char display_line[4][11];            // 4x10 character display lines
extern unsigned char display_changed;      // Display update requested flag
extern char display_line[4][11];            // (duplicate) 4x10 character display lines
char ssid_display[10];                      // Stored SSID string
char ip_display1[10];                       // Stored IP address (part 1)
char ip_display2[10];                       // Stored IP address (part 2)

// -----------------------------------------------------------------------------
// Functions
// -----------------------------------------------------------------------------
void LF_BOARD_movement(void);               // Black-line follow movement manager

#endif // IOT_H



