/** @file    game.c
    @authors Katherine Irving Seguel, Tara Stevens
    @date    4 October 2024
    @brief   Main file for running Battleship game
*/
//sdfkdsjf
#include "place_ship.h"
#include "determine_player.h"
#include "letter_display.h"
#include "shot_placement.h"
#include "led.h"
#include "game_logic.h"
//sdfhjdkslf
/** Definition for the ON state, used to turn LEDs on. */
#define ON 1
/** Definition for the OFF state, used to turn LEDs off. */
#define OFF 0
/** String value to display at the start of the game. */
#define WELCOME "BATTLESHIP"
/** Time value used for delays in the game. */
#define DELAY_TIME 1
//hgjgk

//time

/** 
 * Initializes all the necessary components required to start the game.
 */
void initiation(void) {
    system_init();
    button_init();
    navswitch_init();
    led_init();
    led_set(LED1, OFF);
    tinygl_init(PACER_RATE);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_font_set(&font5x7_1);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    ir_uart_init();
    pacer_init(PACER_RATE);
}

/** 
 * Main function to run the Battleship game.
 */
int main(void) {
    initiation();                           // Initialize the system and components
    display_text(WELCOME);                  // Display welcome message
    bool is_player1 = player_determine();   // Determine if the player is Player 
    Ship_Placement placement; 
    initialise_ship_placement(&placement);  // Set Ship_Placement to default values
    placement_of_ship(&placement, SHIP_1);  // Place Ship 1
    placement_of_ship(&placement, SHIP_2);  // Place Ship 2
    tinygl_clear();
    draw_block(&placement);                 // Display both ships on the matrix
    tinygl_update(); 
    delay(DELAY_TIME);                      // Wait for DELAY_TIME while displaying ship placed
    tinygl_clear();

    bool shot[HEIGHT][WIDTH] = {false};     // Initialize shot tracking array
    Shooting shot_hit;
    initialise_shot(&shot_hit);             // Initialize Shooting structure to default values
    game_logic(&shot_hit, shot, &placement,is_player1); // Start the game logic
    return 0;
}
//TEST
