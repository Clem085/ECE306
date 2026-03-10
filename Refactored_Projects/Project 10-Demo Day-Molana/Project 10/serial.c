/* ============================================================================
 * Serial Communication Module
 *
 * File        : serial.c
 * Description : Handles UART communication for MSP430 microcontroller
 *               - Manages two UART ports (UCA0 and UCA1)
 *               - Supports multiple baud rates (115200 and 460800)
 *               - Implements ring buffers for reliable data transfer
 *               - Processes IoT command messages with state tracking
 *
 * Author      : Molana
 * Created     : March 2025
 * ============================================================================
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

// ----------------------------
// Global Variable Definitions
// ----------------------------

// Ring buffer and communication control variables
volatile unsigned int iot_rx_wr; // IoT RX ring buffer write index
extern volatile unsigned int tx_index; // Transmit buffer index
extern volatile unsigned char IOT_2_PC[SMALL_RING_SIZE]; // IOT -> PC buffer
extern volatile unsigned char PC_2_IOT[SMALL_RING_SIZE]; // PC -> IOT buffer
extern volatile char USB_Ring_Rx[SMALL_RING_SIZE];       // USB RX buffer
extern volatile char IOT_Ring_Rx[LARGE_RING_SIZE];       // IoT RX ring buffer
extern volatile char Rx_display[SMALL_RING_SIZE];        // Temporary display RX buffer
extern volatile char ssid_display[SSID_SIZE];            // Buffer for captured SSID
extern volatile char ip_display1[SSID_SIZE];             // Buffer for part 1 of IP address
extern volatile char ip_display2[SSID_SIZE];             // Buffer for part 2 of IP address
extern volatile char iot_TX_buf[LARGE_RING_SIZE];        // IoT TX buffer

extern unsigned int direct_iot;

volatile unsigned int iot_tx;
extern volatile unsigned int usb_rx_wr;

volatile unsigned int iot_receive;
volatile unsigned int temp;
volatile unsigned int temp1;

char pb_index;
unsigned int transmit_done;
extern unsigned int clear_display;

char display_line[4][11];
volatile unsigned char update_display;
volatile unsigned char display_changed;

char transmit_state;

// Flags and indices for parsing IoT responses
unsigned int ssid_index = 0;
unsigned int ip_index1 = 0;
unsigned int ip_index2 = 0;
unsigned int ssid_record_flag;
unsigned int ip_record_flag;
unsigned int period_record;
unsigned int group1_flag;
unsigned int group2_flag;

unsigned int ping = 0;
unsigned int prevping = 0;

char pinging1[] = "AT+PING=\"www.google.com\"\r\n";


// ----------------------------
// UART Transmit Control
// ----------------------------

// Starts a transmit operation on UART A0
void USCI_A0_transmit(void){
    iot_rx_wr = 0;         // Reset write index
    UCA0IE |= UCTXIE;      // Enable TX interrupt for A0
}

// Starts a transmit operation on UART A1
void USCI_A1_transmit(void){
    pb_index = 0;          // Reset write index
    UCA1IE |= UCTXIE;      // Enable TX interrupt for A1
}

// ----------------------------
// UART A0 Initialization
// ----------------------------

void Init_Serial_UCA0(void){
    // Configure UART A0 for 115200 baud, 8N1, SMCLK

    UCA0CTLW0 = 0;                  // Reset UART control
    UCA0CTLW0 |= UCSWRST;          // Hold in reset
    UCA0CTLW0 |= UCSSEL__SMCLK;    // SMCLK as clock source

    // Configuration for 8-bit, no parity, 1 stop bit
    UCA0CTLW0 &= ~UCMSB;
    UCA0CTLW0 &= ~UCSPB;
    UCA0CTLW0 &= ~UCPEN;
    UCA0CTLW0 &= ~UCSYNC;
    UCA0CTLW0 &= ~UC7BIT;
    UCA0CTLW0 |= UCMODE_0;

    // Baud rate: 115200
    UCA0BRW = 4;
    UCA0MCTLW = 0x5551;            // Modulation settings

    UCA0CTLW0 &= ~UCSWRST;         // Release from reset
    UCA0IE |= UCRXIE;              // Enable RX interrupt
}

// ----------------------------
// UART A1 Initialization
// ----------------------------

void Init_Serial_UCA1(void){
    // Configure UART A1 for 460800 baud, 8N1, SMCLK

    UCA1CTLW0 = 0;
    UCA1CTLW0 |= UCSWRST;
    UCA1CTLW0 |= UCSSEL__SMCLK;

    // Configuration for 8-bit, no parity, 1 stop bit
    UCA1CTLW0 &= ~UCMSB;
    UCA1CTLW0 &= ~UCSPB;
    UCA1CTLW0 &= ~UCPEN;
    UCA1CTLW0 &= ~UCSYNC;
    UCA1CTLW0 &= ~UC7BIT;
    UCA1CTLW0 |= UCMODE_0;

    // Baud rate: 460800
    UCA1BRW = 4;
    UCA1MCTLW = 0x5551;

    UCA1CTLW0 &= ~UCSWRST;
    UCA1IE |= UCRXIE;              // Enable RX interrupt
}

// ----------------------------
// UART A0 ISR - Handles IoT Communication
// ----------------------------

#pragma vector = EUSCI_A0_VECTOR
__interrupt void eUSCI_A0_ISR(void){
    switch(__even_in_range(UCA0IV, 0x08)){
    case 0:
        break;

    case 2: // RXIFG - Data received from IoT
        iot_receive = UCA0RXBUF;
        temp1 = iot_receive;

        if (temp1 != 0x00){
            UCA1TXBUF = temp1; // Echo to USB

            // Store byte in ring buffer
            iot_TX_buf[iot_rx_wr] = temp1;

            // SSID capture logic
            if (ssid_record_flag){
                if(temp1 != '"') ssid_display[ssid_index++] = temp1;
                if (temp1 == '"' || ssid_index == 10) ssid_record_flag = 0;
            }
            if (ssid_index < 10 &&
                iot_TX_buf[iot_rx_wr - 1] == ':' &&
                iot_TX_buf[iot_rx_wr] == '"'){
                ssid_record_flag = 1;
            }

            // IP address capture logic
            if (ip_record_flag){
                if (period_record < 3 && temp1 == '.') period_record++;
                if (group1_flag) ip_display1[ip_index1++] = temp1;
                if (group2_flag && temp1 != '"') ip_display2[ip_index2++] = temp1;
                if (period_record == 2) {
                    group1_flag = 0;
                    group2_flag = 1;
                }
                if (temp1 == '"') ip_record_flag = 0;
            }

            if (ip_index1 == 0 &&
                iot_TX_buf[iot_rx_wr - 2] == 'P' &&
                iot_TX_buf[iot_rx_wr - 1] == ',' &&
                iot_TX_buf[iot_rx_wr] == '"'){
                group1_flag = 1;
                ip_record_flag = 1;
            }

            iot_rx_wr++;
        }

        // Wrap around buffer index
        if(iot_rx_wr >= sizeof(iot_TX_buf)){
            iot_rx_wr = BEGINNING;
        }
        break;

    case 4: // TXIFG - Transmit buffer ready (not used here)
        break;

    default: break;
    }
}

// ----------------------------
// UART A1 ISR - Handles USB Serial Comm
// ----------------------------

#pragma vector = EUSCI_A1_VECTOR
__interrupt void eUSCI_A1_ISR(void){

    switch(__even_in_range(UCA1IV, 0x08)){
    case 0: break;

    case 2: // RXIFG - Received data from PC via USB
        temp = UCA1RXBUF;
        UCA0TXBUF = temp; // Echo to IoT
        break;

    case 4: // TXIFG - Transmitting to PC
        UCA0TXBUF = IOT_Ring_Rx[tx_index];
        IOT_Ring_Rx[tx_index++] = 0;

        // End of string condition
        if(IOT_Ring_Rx[tx_index] == 0x00){
            UCA1IE &= ~UCTXIE;
            iot_tx = 0;
            transmit_done = 1;
            clear_display = 0;
        }
        break;

    default: break;
    }
}

// ----------------------------
// Ping Message Handler
// ----------------------------

void DontKickMe(void){
    if(prevping != ping){
        tx_index = 0;

        unsigned int i;  // Declare loop counter outside the for-loop
        for (i = 0; pinging1[i] != '\0'; i++){
            IOT_Ring_Rx[i] = pinging1[i];
        }
        IOT_Ring_Rx[i] = '\0';  // Null-terminate the destination string

        UCA1IE |= UCTXIE;              // Enable TX interrupt to send ping
        prevping = ping;
    }
}
