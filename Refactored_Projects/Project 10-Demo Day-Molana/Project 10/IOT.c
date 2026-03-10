//------------------------------------------------------------------------------
/*------------------------------------------------------------------------------
 * IOTSTUFF - Handles all IOT communication and command processing
 *
 * Description:
 *   Manages IOT device initialization, communication, and command processing
 *   including WiFi setup, server configuration, and movement control commands
 *------------------------------------------------------------------------------*/
#include "LCD.h"       // LCD control functions
#include "Timers.h"    // Timer functions
#include "functions.h" // Custom function declarations
#include "macros.h"    // Macro definitions
#include "msp430.h"    // MSP430 hardware definitions
#include "ports.h"     // Port/pin definitions
#include "strings.h"   // String constants
#include "switches.h"  // Switch handling
#include "wheels.h"    // Wheel/motor control
#include <stdio.h>

// --- Display and Screen ---
extern char display_line[4][11];
extern volatile unsigned char display_changed;
char ssid_display[SSID_SIZE];
char ip_display1[SSID_SIZE];
char ip_display2[SSID_SIZE];
unsigned int displayclr = 0;
char sheet = '0';

// --- IOT Communication ---
char stop_save_sett[] = "AT+SYSSTORE=0\r\n";
char update_conn_sett[] = "AT+CIPMUX=1\r\n";
char conf_server[] = "AT+CIPSERVER=1,8080\r\n";
char SSID_access[] = "AT+CWJAP?\r\n";
char IP_access[] = "AT+CIFSR\r\n";
char check_okay[] = "AT\r\n";
char pin[] = "5050";

volatile char IOT_Ring_Rx[LARGE_RING_SIZE];
volatile char iot_TX_buf[LARGE_RING_SIZE];
volatile unsigned int tx_index;
unsigned int command4_flag;

// --- IOT State ---
unsigned int initialize_done;
unsigned int IotTime;
unsigned int response_parse = 0;
int Index_Trav;

// --- Command and Movement ---
unsigned int Set_Time;
volatile char commanding_send;
unsigned int RunTime_flag;
unsigned int RunTime;
unsigned int movement;
unsigned int state;
unsigned int InitCommandState;
unsigned int direction;
unsigned int SemiCircCounter;
extern unsigned int FlagWait;
extern unsigned int Waitcount;

// --- Sensors ---
unsigned int ADC_Left_Detect;
unsigned int ADC_Right_Detect;






//------------------------------------------------------------------------------
// IOTSTUFF - Handles all IOT communication and command processing
//------------------------------------------------------------------------------
#define COPY_AND_SEND(cmd)                      \
  do {                                          \
    for (i = 0; (cmd)[i] != '\0'; ++i)          \
      IOT_Ring_Rx[i] = (cmd)[i];                \
    IOT_Ring_Rx[i] = '\0';                      \
    UCA1IE |= UCTXIE;                           \
  } while (0)

void IOTSTUFF(void) {
    static unsigned int initial_process = 0;   // Tracks which AT step we’re on
    unsigned int i;                            // Loop index for COPY_AND_SEND

    switch (initialize_done) {
    // --------------------------------------------------------------------------
    // PHASE 1: IOT Initialization (initialize_done == 0)
    // --------------------------------------------------------------------------
    case 0:
        if (IotTime < 15) {
            if (IotTime <= 10) {
                strcpy(display_line[0], "   IOT    ");
                strcpy(display_line[1], "   OFF    ");
            } else {
                P3OUT |= IOT_EN;
                strcpy(display_line[0], "   IOT    ");
                strcpy(display_line[1], "   ON     ");
                initial_process = 1;
            }
            display_changed = TRUE;
        }
        else if (IotTime < 30) {
            Index_Trav = 1;
        }
        else if (IotTime < 50) {
            switch (initial_process) {
            case 1:
                strcpy(display_line[3], "    1     ");
                display_changed = TRUE;
                if (iot_TX_buf[response_parse++] == '\r' &&
                    iot_TX_buf[response_parse - 2] == 'P') {
                    COPY_AND_SEND(stop_save_sett);
                    initial_process = 2;
                    response_parse = 0;
                    memset((char *)IOT_Ring_Rx, 0, LARGE_RING_SIZE);
                }
                break;
            case 2:
                strcpy(display_line[3], "    2     ");
                display_changed = TRUE;
                if (iot_TX_buf[response_parse++] == '\r' &&
                    iot_TX_buf[response_parse - 2] == 'K') {
                    tx_index = 0;
                    COPY_AND_SEND(update_conn_sett);
                    initial_process = 3;
                    response_parse = 0;
                }
                break;
            case 3:
                strcpy(display_line[3], "    3     ");
                display_changed = TRUE;
                if (iot_TX_buf[response_parse++] == '\r' &&
                    iot_TX_buf[response_parse - 10] == 'X') {
                    tx_index = 0;
                    COPY_AND_SEND(conf_server);
                    initial_process = 4;
                    response_parse = 0;
                }
                break;
            case 4:
                strcpy(display_line[3], "    4     ");
                display_changed = TRUE;
                if (iot_TX_buf[response_parse++] == '\r' &&
                    iot_TX_buf[response_parse + 23] == '8') {
                    tx_index = 0;
                    COPY_AND_SEND(SSID_access);
                    initial_process = 5;
                    response_parse = 0;
                }
                break;
            case 5:
                strcpy(display_line[3], "    5     ");
                for (i = 0; i < 4; ++i)
                    strcpy(display_line[i], "          ");
                display_changed = TRUE;
                initial_process = 6;
                break;
            case 6:
                strcpy(display_line[3], "    6     ");
                display_changed = TRUE;
                if (iot_TX_buf[response_parse++] == '\r' &&
                    iot_TX_buf[response_parse - 9] == ',') {
                    tx_index = 0;
                    COPY_AND_SEND(IP_access);
                    initial_process = 7;
                    response_parse = 0;
                    command4_flag = 0;
                }
                break;
            case 7:
                Index_Trav = 0;
                strcpy(display_line[3], "    7     ");
                display_changed = TRUE;
                if (iot_TX_buf[response_parse++] == '\r' &&
                    iot_TX_buf[response_parse - 8] == '"') {
                    tx_index = 0;
                    COPY_AND_SEND(check_okay);
                    initial_process = 8;
                    response_parse = 0;
                    for (i = 0; i < 4; ++i)
                        strcpy(display_line[i], "          ");
                    display_changed = TRUE;
                }
                if (response_parse > 31) response_parse = 0;
                if (tx_index      > 31) tx_index      = 0;
                break;
            case 8:
                strcpy(display_line[3], "    8     ");
                strcpy(display_line[0], "  READY!  ");
                display_changed = TRUE;
                initialize_done = 1;
                break;
            }
        }
        break;

    // --------------------------------------------------------------------------
    // PHASE 2: Command Processing (initialize_done == 1)
    // --------------------------------------------------------------------------
    case 1:
        DontKickMe();            // Reset watchdog/prevent timeout
        Index_Trav = 0;

        // Look for '^' then a 4-digit PIN
        if (iot_TX_buf[response_parse++] == '^') {
            int m;
            int match = 1;
            for (m = 0; m < 4; ++m) {
                if (iot_TX_buf[response_parse + m] != pin[m]) {
                    match = 0;
                    break;
                }
            }
            if (match) {
                response_parse += 4;    // Skip over PIN
                char cmd = iot_TX_buf[response_parse];
                char arg = iot_TX_buf[response_parse + 1];
                Set_Time = arg - '0';

                if (!movement) {
                    // Map command to movement state
                    switch (cmd) {
                    case 'F': commanding_send = FORWARDS; break;
                    case 'B': commanding_send = BACK;     break;
                    case 'R': commanding_send = RIGHT;    break;
                    case 'L': commanding_send = LEFT;     break;
                    case 'S': commanding_send = WAIT;     break;
                    case 'I':
                        commanding_send = INTERCEPT;
                        Set_Time = arg;
                        InitCommandState = 0;
                        state = WAIT;
                        break;
                    case 'A':
                        commanding_send = ARRIVED;
                        Set_Time = 10;
                        sheet = arg;
                        break;
                    case 'e':
                        commanding_send = EXIT;
                        RunTime_flag = 1;
                        Off_Case();
                        break;
                    case 's':
                        commanding_send = SLOWRIGHT;
                        RunTime_flag = 1;
                        Off_Case();
                        SemiCircCounter = 0;
                        FlagWait = FALSE;
                        Waitcount = 0;
                        break;
                    case 'd':
                        commanding_send = DIRECTION;
                        direction = arg - '0';
                        RunTime_flag = 1;
                        break;
                    }
                    RunTime = 0;
                    for (m = 0; m < LARGE_RING_SIZE; ++m)
                        iot_TX_buf[m] = 0;
                }
            }
        }
        if (response_parse > 31) response_parse = 0;

        {
            char tempStr[10];
            switch (commanding_send) {
            case WAIT:
                displayclr = 0;
                motor_off();
                if (RunTime < 50) {
                    dispPrint(ssid_display, '1');
                    dispPrint("IP address",    '2');
                    dispPrint(ip_display1,     '3');
                    dispPrint(ip_display2,     '4');
                } else {
                    strcpy(display_line[1], " WAITDONE ");
                    strcpy(display_line[3], "         W");
                }
                display_changed = TRUE;
                break;

            case FORWARDS:
                move_test(5);
                tempStr[0] = 'F';
                for (i = 0; ip_display2[i] && i < 8; ++i)
                    tempStr[i+1] = ip_display2[i];
                tempStr[i+1] = '\0';
                dispPrint(tempStr, '4');
                display_changed = TRUE;
                if (RunTime > Set_Time) {
                    commanding_send = WAIT; RunTime_flag = 0;
                    motor_off(); RunTime = 0; movement = 0;
                }
                break;

            case BACK:
                move_test(6);
                tempStr[0] = 'B';
                for (i = 0; ip_display2[i] && i < 8; ++i)
                    tempStr[i+1] = ip_display2[i];
                tempStr[i+1] = '\0';
                dispPrint(tempStr, '4');
                display_changed = TRUE;
                if (RunTime > Set_Time) {
                    commanding_send = WAIT; RunTime_flag = 0;
                    motor_off(); RunTime = 0; movement = 0;
                }
                break;

            case RIGHT:
                RightMove();
                tempStr[0] = 'R';
                for (i = 0; ip_display2[i] && i < 8; ++i)
                    tempStr[i+1] = ip_display2[i];
                tempStr[i+1] = '\0';
                dispPrint(tempStr, '4');
                display_changed = TRUE;
                if (RunTime >= Set_Time) {
                    commanding_send = WAIT; RunTime_flag = 0;
                    motor_off(); RunTime = 0; movement = 0;
                }
                break;

            case LEFT:
                LeftMove();
                tempStr[0] = 'L';
                for (i = 0; ip_display2[i] && i < 8; ++i)
                    tempStr[i+1] = ip_display2[i];
                tempStr[i+1] = '\0';
                dispPrint(tempStr, '4');
                display_changed = TRUE;
                if (RunTime >= Set_Time) {
                    commanding_send = WAIT; RunTime_flag = 0;
                    motor_off(); RunTime = 0; movement = 0;
                }
                break;

            case INTERCEPT:
                P6OUT ^= GRN_LED;
                HexToBCD(ADC_Left_Detect);
                adc_line(2, 2);
                HexToBCD(ADC_Right_Detect);
                adc_line(3, 2);
                display_changed = TRUE;
                CasesForInterceptingBL();
                break;

            case ARRIVED:
                strcpy(display_line[0], "          ");
                display_changed = TRUE;
                Display_complete();
                if (RunTime >= Set_Time) {
                    commanding_send = WAIT; RunTime_flag = 0;
                    motor_off(); RunTime = 0; movement = 0;
                }
                break;

            case EXIT:
                new_forward();
                tempStr[0] = 'e';
                for (i = 0; ip_display2[i] && i < 8; ++i)
                    tempStr[i+1] = ip_display2[i];
                tempStr[i+1] = '\0';
                dispPrint(tempStr, '4');
                display_changed = TRUE;
                if (RunTime > Set_Time * 10) {
                    commanding_send = WAIT; RunTime_flag = 0;
                    motor_off(); RunTime = 0; movement = 0;
                }
                break;

            case SLOWRIGHT:
                semicirclert();
                break;

            case DIRECTION:
                move_test(direction);
                tempStr[0] = 'd';
                for (i = 0; ip_display2[i] && i < 8; ++i)
                    tempStr[i+1] = ip_display2[i];
                tempStr[i+1] = '\0';
                dispPrint(tempStr, '4');
                display_changed = TRUE;
                if (RunTime > Set_Time) {
                    commanding_send = WAIT; RunTime_flag = 0;
                    motor_off(); RunTime = 0; movement = 0;
                }
                break;

            default:
                break;
            }
        }
        break;

    default:
        break;
    }
}





//------------------------------------------------------------------------------
// Helper: Clear all display lines and set state back to WAIT
void clearDisplayAndWait(void) {
  int i;
  for (i = 0; i < 4; i++) {
    strcpy(display_line[i], "          ");
  }
  display_changed = TRUE;
  motor_off();
  state = WAIT;
}

//------------------------------------------------------------------------------
// Helper: Handles common transition logic after motion completes
void handleMotionComplete(void) {
  RunTime_flag = 0;
  motor_off();
  RunTime = 0;

  if (InitCommandState == 0) {
    InitCommandState++;
    clearDisplayAndWait();
  } else {
    Set_Time = 'I'; // Move to blackline state machine
  }
}
