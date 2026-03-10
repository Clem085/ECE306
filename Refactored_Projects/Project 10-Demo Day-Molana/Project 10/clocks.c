//  Description: This file contains the Clock Initialization
//
//  Jim Carlson
//  Jan 204
//  Built with Code Composer Version: CCS12.5.0.00007_win64
// ------------------------------------------------------------------------------

#include "msp430.h"
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"

// MACROS========================================================================

void Init_Clocks(void);
void Software_Trim(void);

void Init_Clocks(void) {
// -----------------------------------------------------------------------------
// Clock Configurations
// ----------------------------------------------------------------------------- 
  WDTCTL = WDTPW | WDTHOLD;  // Disable watchdog

  do {
    CSCTL7 &= ~XT1OFFG;      // Clear XT1 fault flag
    CSCTL7 &= ~DCOFFG;       // Clear DCO fault flag
    SFRIFG1 &= ~OFIFG;
  } while (SFRIFG1 & OFIFG); // Test oscillator fault flag

  __bis_SR_register(SCG0);   // Disable FLL

  CSCTL1 = DCOFTRIMEN_1 | DCOFTRIM0 | DCOFTRIM1 | DCORSEL_3;
  CSCTL2 = FLLD_0 + 243;
  CSCTL3 |= SELREF__XT1CLK;

  __delay_cycles(3);

  __bic_SR_register(SCG0);   // Enable FLL

  Software_Trim();           // Software Trim to get the best DCOFTRIM value

  CSCTL4 = SELA__XT1CLK | SELMS__DCOCLKDIV;

  CSCTL5 |= DIVM__1 | DIVS__1; // MCLK = DCOCLK = 8MHz, SMCLK = 8MHz

  PM5CTL0 &= ~LOCKLPM5;      // Enable previously configured port settings
}

void Software_Trim(void) {
// --COPYRIGHT--,BSD_EX
// Copyright (c) 2014, Texas Instruments Incorporated
// All rights reserved.
  unsigned int oldDcoTap = 0xffff;
  unsigned int newDcoTap = 0xffff;
  unsigned int newDcoDelta = 0xffff;
  unsigned int bestDcoDelta = 0xffff;
  unsigned int csCtl0Copy = 0;
  unsigned int csCtl1Copy = 0;
  unsigned int csCtl0Read = 0;
  unsigned int csCtl1Read = 0;
  unsigned int dcoFreqTrim = 3;
  unsigned char endLoop = 0;

  do {
    CSCTL0 = 0x100;                         // DCO Tap = 256
    do {
      CSCTL7 &= ~DCOFFG;                    // Clear DCO fault flag
    } while (CSCTL7 & DCOFFG);               // Test DCO fault flag

    __delay_cycles(3000);                   // Wait (assuming MCLK = 1MHz)

    while ((CSCTL7 & (FLLUNLOCK0 | FLLUNLOCK1)) && ((CSCTL7 & DCOFFG) == 0));

    csCtl0Read = CSCTL0;
    csCtl1Read = CSCTL1;

    oldDcoTap = newDcoTap;
    newDcoTap = csCtl0Read & 0x01FF;
    dcoFreqTrim = (csCtl1Read & 0x0070) >> 4;

    if (newDcoTap < 256) {
      newDcoDelta = 256 - newDcoTap;
      if ((oldDcoTap != 0xffff) && (oldDcoTap >= 256)) {
        endLoop = 1;
      } else {
        dcoFreqTrim--;
        CSCTL1 = (csCtl1Read & (~DCOFTRIM)) | (dcoFreqTrim << 4);
      }
    } else {
      newDcoDelta = newDcoTap - 256;
      if (oldDcoTap < 256) {
        endLoop = 1;
      } else {
        dcoFreqTrim++;
        CSCTL1 = (csCtl1Read & (~DCOFTRIM)) | (dcoFreqTrim << 4);
      }
    }

    if (newDcoDelta < bestDcoDelta) {
      csCtl0Copy = csCtl0Read;
      csCtl1Copy = csCtl1Read;
      bestDcoDelta = newDcoDelta;
    }
  } while (endLoop == 0);

  CSCTL0 = csCtl0Copy;
  CSCTL1 = csCtl1Copy;

  while (CSCTL7 & (FLLUNLOCK0 | FLLUNLOCK1)); // Poll until FLL is locked
}
