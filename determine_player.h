/** 
 * @file    determine_player.h
 * @authors Katherine Irving Seguel, Tara Stevens
 * @date    14 October 2024
 * @brief   Setup to determine Player 1 and Player 2.
 *
 * This module handles the logic for determining which player will be assigned as Player 1 
 * and Player 2. The first player to push the navigation switch becomes Player 1, with the 
 * other player automatically assigned as Player 2.
 */

#ifndef DETERMINE_PLAYER_H
#define DETERMINE_PLAYER_H

#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"

/** 
 * This function uses the navigation switch to determine which of the two players 
 * will be "Player 1" and who will be "Player 2". The first player to push down the 
 * navigation switch becomes "Player 1", and the other player automatically becomes "Player 2".
 * 
 * @return 1 if the player is the first to push the navigation button, indicating they are Player 1, 
 *         and 0 if not (meaning they are Player 2).
 */
bool player_determine(void);

#endif