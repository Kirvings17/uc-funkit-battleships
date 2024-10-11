/** @file    letter_display.h
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Determines and saves the position of the shots fired
*/

#ifndef LETTERDISPLAY_H
#define LETTERDISPLAY_H
#define DELAY_VALUE 5/4
#define PACER_RATE 500
#define MESSAGE_RATE 10

#include <string.h>
#include <stdint.h>
#include "tinygl.h"
#include "display.h"

void displaytext(char* text);
void display_character(char character);
#endif


