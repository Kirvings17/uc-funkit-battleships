/** 
 * @file    letter_display.c
 * @authors Katherine Irving Seguel, Tara Stevens
 * @date    14 October 2024
* @brief    Provides functionality to display text on the LED matrix screen and 
 *          includes a function for delaying program execution for a specified duration.
 * 
 * This module defines a function that displays a given string on the LED matrix 
 * for the appropriate duration, ensuring it only appears once. Additionally, it 
 * provides a delay function that pauses the program for a specified amount of time, 
 * allowing the LED matrix to continue updating during the delay.
 */

#include "letter_display.h"



/** 
 * Displays the given string on the matrix screen exactly once. 
 * The display duration is calculated based on the string length and pacer settings.
 * 
    @param text  The string to display on the LED matrix.
    @return void  */
void display_text(char* text) {
    tinygl_text(text); // Initialize the text display
    uint16_t loop_count = 0;
    uint16_t loop_time = strlen(text) * (PACER_RATE * DELAY_VALUE); // Calcualte display duration
    
    while (loop_count < loop_time) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        loop_count++; // Increase counter
    }
     // Clear the display after the text is shown
    tinygl_clear();
    tinygl_update();
}
/** 
 * Delays the program execution for a specified duration based on the provided 
 * time, pacer rate, and delay value. During the delay, the LED matrix is 
 * periodically updated to ensure smooth operation.
 * 
 * @param time  The duration multiplier for the delay.
 * @return void
 */
void delay(int time) {
    uint16_t loop_count = 0;
    uint16_t loop_time = time * (PACER_RATE * DELAY_VALUE); // Calculate the total loop time
    pacer_wait();
    while (loop_count < loop_time) {
        pacer_wait();
        tinygl_update(); 
        loop_count++;
    }
}

