/** 
 * @file    game_logic.c
 * @authors Katherine Irving Seguel, Tara Stevens
 * @date    14 October 2024
 * @brief   Contains the logic of the game, including functions each player 
 *          will perform based on their role. This file handles communication 
 *          between players, tracks hits, and checks if a ship has been hit or not and 
 *          who won or lost the game .
 */
#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "place_ship.h"
#include "missile_placement.h"
#include "led.h"
#include "determine_player.h"
#include "tinygl.h"
#include "letter_display.h"

/**
* LED state for ON
*/
#define ON 1
/**
* LED state for OFF
*/
#define OFF 0
/**
* Message displayed when a hit is made
*/
#define HIT_MESSAGE "HIT"
/**
* Message displayed when a shot misses
*/
#define MISS_MESSAGE "MISS"
/**
* Character representing a hit message
*/
#define HIT_CHARACTER 'H'
/**
* Character representing a miss message
*/
#define MISS_CHARACTER 'M'
/**
* Character representing a WIN message
*/
#define WIN_CHARACTER 'W'
/**
* Acknowledgment character used in communication
*/
#define ACK '@'
/**
 * Message displayed when the player wins
 */
#define WON_MESSAGE "CONGRATULATION YOU WIN"
/**
 * Message displayed when the player loses
 */
#define LOSE_MESSAGE "GAME OVER YOU LOST"

/** 
 * Enum representing the roles a player can have during the game.
 * The player can either be the sender, who initiates the shot, 
 * or the receiver, who responds to the shot.
 */
typedef enum {
    SENDER, /**< Player role for initiating a shot. */
    RECEIVER  /**< Player role for receiving and responding to a shot. */
} Role_t;

/** 
 * funtion cheks if letter is in the array placed_letter
 * @param letter cahrachter tah trepresesnt a location 
 * @return 1 if it is inise the array else it will return 0.
 */
bool is_character_in_placed_letters(char letter);
/** 
 * Adds ship positions to the placed_letter array, tracking distinct points 
 * and ensuring no overlaps. Increments `distinct_point_place` as new points are added.
 * 
 * @param placement  Pointer to the Ship_Placement structure storing ship data.
 */

void add_shot(Ship_Placement* placement) ;
/** 
 * Checks if a shot hits one of the player's ships.
 * 
 * @param shot  Character representing the shot's location.
 * @return true if the shot is a hit, otherwise false.
 */
bool check_shot(char shot);
/** 
 * Assigns the starting role for the player based on whether they are Player 1.
 * 
 * @param is_player1  Boolean indicating whether the player is Player 1.
 */
void give_role(bool is_player1);
/** 
 * Switches the current player's role between SENDER and RECEIVER.
 */
void switch_roles_during_game(void);
/** 
 * Handles the actions of the sender player. The sender places a shot, sends it to the opponent, 
 * and processes the opponent's response. If the opponent acknowledges a hit or miss, 
 * the sender switches roles. The content of the received message will be displayed on the matrix, 
 * and the blue light will turn on while the player’s role is set to SENDER.
 * 
 * @param shot_hit  Pointer to the `Shooting` structure holding the shot data.
 * @param shot      2D array tracking the locations of fired shots.
 */
void sender_action(Shooting *shot_hit , bool shot[HEIGHT][WIDTH]);
/** 
 * Manages the receiver's actions. Processes incoming shots and responds 
 * with a hit or miss message. If all ship points are hit, it sends a win message. 
 * Before switching roles, the receiver must receive an ACK message.
 */
void receiver_action(void);
/** 
 * Controls the main game logic, managing roles and turns between players until there is a winner.
 * 
 * @param shot_hit   Pointer to the Shooting structure holding shot data.
 * @param shot       2D array tracking fired shots.
 * @param placement  Pointer to the Ship_Placement structure storing ship data.
 * @param is_player1 Boolean indicating whether the player is Player 1.
 */
void game_logic (Shooting *shot_hit, bool shot[HEIGHT][WIDTH], Ship_Placement* placement, bool is_player1) ;
#endif 