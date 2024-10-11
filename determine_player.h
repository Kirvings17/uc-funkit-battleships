/** @file    determine_player.h
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Set up to determine player 1 and player 2
*/

#ifndef DETERMINE_PLAYER_H
#define DETERMINE_PLAYER_H

#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"

void display_character(char character);
bool player_determine(void);

#endif