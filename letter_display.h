/** @file    letter_display.h
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Displays text on LED screen
*/

#ifndef LETTER_DISPLAY_H
#define LETTER_DISPLAY_H
#define DELAY_VALUE 5/4
#define PACER_RATE 500
#define MESSAGE_RATE 10

#include <string.h>
#include <stdint.h>
#include "tinygl.h"
#include "display.h"

void display_text(char* text);
void display_character(char character);
#endif


