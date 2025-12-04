/** 
 * @file    letter_display.h
 *  @authors Katherine Irving Seguel, Tara Stevens
 * @date    6 October 2024
 * @brief   Provides functionality to display text on the LED matrix screen and 
 *          includes a function for delaying program execution for a specified duration.
 * 
 * This module defines a function that displays a given string on the LED matrix 
 * for the appropriate duration, ensuring it only appears once. Additionally, it 
 * provides a delay function that pauses the program for a specified amount of time, 
 * allowing the LED matrix to continue updating during the delay.
 */

#ifndef LETTER_DISPLAY_H
#define LETTER_DISPLAY_H
/** 
 * This delay value adds extra milliseconds to the text display duration 
 * to prevent the text from being cut off prematurely. It ensures smooth 
 * scrolling and avoids timing offset errors.
 */
#define DELAY_VALUE 5/4
/** 
 * The pacer rate value, in Hz, used to control the timing of the pacer loop.
 */
#define PACER_RATE 500
/** 
 * The message rate, which defines the speed at which text scrolls across 
 * the LED matrix.
 */
#define MESSAGE_RATE 10

#include <string.h>
#include <stdint.h>
#include "tinygl.h"
#include "display.h"
#include "pacer.h"
/** 
 * Displays the given string on the matrix screen exactly once. 
 * The display duration is calculated based on the string length and pacer settings.
 * 
    @param text  The string to display on the LED matrix.
    @return void  */
void display_text(char* text);

/** 
 * Delays the program execution for a specified duration based on the provided 
 * time, pacer rate, and delay value. During the delay, the LED matrix is 
 * periodically updated to ensure smooth operation.
 * 
 * @param time  The duration multiplier for the delay.
 * @return void
 */
void delay(int time);
#endif


