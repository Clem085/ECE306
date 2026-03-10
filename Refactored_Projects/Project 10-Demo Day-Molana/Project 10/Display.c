//===========================================================================
// File Name : Display.c
//
// Description: This file contains the Initialization for display aspects
//
// Created on: Jan, 2025
// Author: Molana Torabi
//===========================================================================

#include "msp430.h"
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"
#include "strings.h"
#include "wheels.h"
#include "Timers.h"
#include "switches.h"
#include <string.h>


extern char adc_char[4];
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern char *display[4];
extern char display_line[4][11];
extern char sheet;
unsigned int ir_setting = 0;                 // IR sensor setting
extern unsigned int ADC_Left_Detect;
extern unsigned int ADC_Right_Detect;
extern unsigned int black_low;
extern unsigned int black_high;

void Display_Process(void){
    if(update_display){
        update_display = 0;
        if(display_changed){
            display_changed = 0;
            Display_Update(0,0,0,0);
        }
    }
}

void Clr_Display(void){
    strcpy(display_line[0], "          ");
    strcpy(display_line[1], "          ");
    strcpy(display_line[2], "          ");
    strcpy(display_line[3], "          ");
    display_changed = TRUE;
}


/**
 * Display “ARRIVED 0X” on the first LCD line, where X is the current sheet.
 */
void Display_complete(void) {
    /* Copy the fixed prefix ("ARRIVED ") into the line buffer */
    memcpy(display_line[0], "ARRIVED ", 8);

    /* Insert the constant '0' and the sheet character */
    display_line[0][8] = '0';
    display_line[0][9] = sheet;

    /* Null-terminate and flag the display for update */
    display_line[0][10] = '\0';
    display_changed = TRUE;
}



/**
 * Center-prints a string to one of the 4 LCD lines.
 *
 * line           Null-terminated text to display (max 10 chars).
 * lineToUpdate   Character '1'..'4' selecting which display_line to update.
 */
void dispPrint(char *line, char lineToUpdate) {
    char tempLine[11];
    int  lineIndex = lineToUpdate - '1';
    int  i, len, spaces;

    // Validate which line (must be '1'–'4')
    if (lineIndex < 0 || lineIndex > 3) {
        strcpy(display_line[0], "-Invalid--");
        display_changed = TRUE;
        return;
    }

    if (line) {
        // Calculate length (cap at 10) and centering offset
        len    = strlen(line);
        if (len > 10) len = 10;
        spaces = (10 - len) / 2;

        // Fill with spaces, then copy text in
        for (i = 0; i < 10; ++i) {
            tempLine[i] = ' ';
        }
        memcpy(tempLine + spaces, line, len);
    } else {
        // Null input fallback
        strcpy(tempLine, " NULL Line ");
    }

    tempLine[10] = '\0';                      // Ensure termination
    strcpy(display_line[lineIndex], tempLine);
    display_changed = TRUE;
}






void adc_line(char line, char location){
    int i;
    unsigned int real_line = line - 1;
    for(i = 0; i < 4; i++) {
        display_line[real_line][i + location] = adc_char[i];
    }
}

