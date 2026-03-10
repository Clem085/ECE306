#include "IOT.h"
#include "LCD.h"
#include "functions.h" // for HEXtoBCD(), Buffer_Process()
#include "macros.h" // for IOT_EN, LARGE_RING_SIZE, SSID_SIZE, FORWARDS, BACK, etc.
#include "msp430.h" // for P3OUT, UCA1IE, UCTXIE
#include "ports.h"

// #include "shapes.h"
#include <string.h>

// -----------------------------------------------------------------------------
// IOT Configure Strings
// -----------------------------------------------------------------------------
volatile char esp_save[] = "AT+SYSSTORE=0\r\n";
volatile char esp_mode[] = "AT+CIPMUX=1\r\n";
volatile char esp_ser[] = "AT+CIPSERVER=1,8080\r\n";
volatile char esp_SSID[] = "AT+CWJAP?\r\n";
volatile char esp_IP[] = "AT+CIFSR\r\n";
volatile char esp_AT[] = "AT\r\n";
volatile char esp_ping1[] = "AT+PING=\"www.google.com\"\r\n";
volatile char esp_ping2[] = "AT+PING=\"www.ncsu.edu\"\r\n";
char pin[] = "7777";

void IOT_Process(void) {
  switch (iot_done) {
  case 0:
    if (iot_boot < 15) {
      if (iot_boot <= 10) {
        strcpy(display_line[0], "   IOT    ");
        strcpy(display_line[1], "   OFF    ");
        strcpy(display_line[2], "          ");
        strcpy(display_line[3], "          ");
        display_changed = TRUE;
      } else {
        P3OUT |= IOT_EN;
        strcpy(display_line[0], "   IOT    ");
        strcpy(display_line[1], "   ON     ");
        strcpy(display_line[2], "          ");
        strcpy(display_line[3], "          ");
        display_changed = TRUE;
        start_init = 1;
      }
    } else if (iot_boot < 30) {
      sp = 1;
    } else if (iot_boot < 50) {
      switch (start_init) {
      case 1:
        sp = 0;
        strcpy(display_line[3], "    1     ");
        display_changed = TRUE;
        if (iot_buffer[res_itr++] == '\r') {
          if (iot_buffer[res_itr - 2] == 'P') {
            strcpy(IOT_Ring_Rx, esp_save);
            UCA1IE |= UCTXIE;
            start_init = 2;
            res_itr = 0;
            while (IOT_Ring_Rx[sp] == 0x00) {
              IOT_Ring_Rx[sp++] = 0;
            }
          }
        }
        break;
      case 2:
        sp = 0;
        strcpy(display_line[3], "    2     ");
        display_changed = TRUE;
        if (iot_buffer[res_itr++] == '\r') {
          if (iot_buffer[res_itr - 2] == 'K') {
            indx_tx = 0;
            strcpy(IOT_Ring_Rx, esp_mode);
            UCA1IE |= UCTXIE;
            start_init = 3;
            res_itr = 0;
          }
        }
        if (res_itr > 31) res_itr = 0;
        if (indx_tx > 31) indx_tx = 0;
        break;
      case 3:
        sp = 0;
        strcpy(display_line[3], "    3     ");
        display_changed = TRUE;
        if (iot_buffer[res_itr++] == '\r') {
          sp = 0;
          if (iot_buffer[res_itr - 10] == 'X') {
            indx_tx = 0;
            strcpy(IOT_Ring_Rx, esp_ser);
            UCA1IE |= UCTXIE;
            start_init = 4;
            res_itr = 0;
          }
        }
        if (res_itr > 31) res_itr = 0;
        if (indx_tx > 31) indx_tx = 0;
        break;
      case 4:
        sp = 0;
        strcpy(display_line[3], "    4     ");
        display_changed = TRUE;
        if (iot_buffer[res_itr++] == '\r') {
          sp = 0;
          if (iot_buffer[res_itr + 23] == '8') {
            indx_tx = 0;
            strcpy(IOT_Ring_Rx, esp_SSID);
            UCA1IE |= UCTXIE;
            start_init = 5;
            res_itr = 0;
          }
        }
        if (res_itr > 31) res_itr = 0;
        if (indx_tx > 31) indx_tx = 0;
        break;
      case 5:
        strcpy(display_line[3], "    5     ");
        display_changed = TRUE;
        strcpy(display_line[1], "          ");
        strcpy(display_line[0], "          ");
        strcpy(display_line[2], "          ");
        strcpy(display_line[3], "          ");
        display_changed = TRUE;
        start_init = 6;
        break;
      case 6:
        sp = 0;
        strcpy(display_line[3], "    6     ");
        display_changed = TRUE;
        if (iot_buffer[res_itr++] == '\r') {
          sp = 0;
          if (iot_buffer[res_itr - 9] == ',') {
            indx_tx = 0;
            strcpy(IOT_Ring_Rx, esp_IP);
            UCA1IE |= UCTXIE;
            start_init = 7;
            res_itr = 0;
            command4_flag = 0;
          }
        }
        if (res_itr > 31) res_itr = 0;
        if (indx_tx > 31) indx_tx = 0;
        break;
      case 7:
        sp = 0;
        strcpy(display_line[3], "    7     ");
        display_changed = TRUE;
        if (iot_buffer[res_itr++] == '\r') {
          sp = 0;
          if (iot_buffer[res_itr - 8] == '"') {
            indx_tx = 0;
            strcpy(IOT_Ring_Rx, esp_AT);
            UCA1IE |= UCTXIE;
            start_init = 8;
            res_itr = 0;
            strcpy(display_line[0], "          ");
            strcpy(display_line[1], "          ");
            strcpy(display_line[2], "          ");
            strcpy(display_line[3], "          ");
            display_changed = TRUE;
          }
        }
        if (res_itr > 31) res_itr = 0;
        if (indx_tx > 31) indx_tx = 0;
        break;
      case 8:
        strcpy(display_line[3], "    8     ");
        display_changed = TRUE;
        iot_done = 1;
        strcpy(display_line[4], "  READY!  ");
        display_changed = TRUE;
        break;
      }
    }
    break;

  case 1:
    test_ping();
    sp = 0;
    if (iot_buffer[res_itr++] == '^') {
      if (iot_buffer[res_itr] == pin[0] &&
          iot_buffer[res_itr + 1] == pin[1] &&
          iot_buffer[res_itr + 2] == pin[2] &&
          iot_buffer[res_itr + 3] == pin[3]) {
        res_itr = res_itr + 4;
        switch (iot_buffer[res_itr]) {
        case 'F':
          if (!movement) {
            setTime = (int)iot_buffer[res_itr + 1] - '0';
            run_time_flag = 1;
            commanding_send = 'F';
            run_time = 0;
            memset(iot_buffer, 0, 32);
          }
          break;
        case 'B':
          if (!movement) {
            setTime = (int)iot_buffer[res_itr + 1] - '0';
            run_time_flag = 1;
            commanding_send = 'B';
            run_time = 0;
            memset(iot_buffer, 0, 32);
          }
          break;
        case 'R':
          if (!movement) {
            setTime = (int)iot_buffer[res_itr + 1] - '0';
            run_time_flag = 1;
            commanding_send = 'R';
            run_time = 0;
            memset(iot_buffer, 0, 32);
          }
          break;
        case 'L':
          if (!movement) {
            setTime = (int)iot_buffer[res_itr + 1] - '0';
            run_time_flag = 1;
            commanding_send = 'L';
            run_time = 0;
            memset(iot_buffer, 0, 32);
          }
          break;
        }
      }
    }
    if (res_itr > 31) res_itr = 0;
    break;
  }
}


void test_ping(void) {
  if (prevping != ping) {
    // P6OUT ^= GRN_LED;
    indx_tx = 0;
    if (ping) {
      strcpy(IOT_Ring_Rx, esp_ping1);
      UCA1IE |= UCTXIE;
      prevping = ping;
    } else {
      strcpy(IOT_Ring_Rx, esp_ping2);
      UCA1IE |= UCTXIE;
      prevping = ping;
    }
  }
}




