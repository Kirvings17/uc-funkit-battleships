#ifndef DETERMINE_PLAYER_H
#define DETERMINE_PLAYER_H

#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"

void display_character (char character);
bool player_determine (void);

#endif