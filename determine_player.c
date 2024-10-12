/** 
 * @file    determine_player.c
 * @authors Katherine Irving Seguel, Tara Stevens
 * @date    14 October 2024
 * @brief   Module for assigning Player 1 and Player 2 using a navegation push-button protocol.
 *
 * This module handles the logic for determining which player will be assigned as Player 1 
 * and Player 2. The first player to push the navigation switch becomes Player 1, with the 
 * other player automatically assigned as Player 2.
 */

#include "determine_player.h"
#include "timer.h"

/** 
 * This function uses the navigation switch to determine which of the two players 
 * will be "Player 1" and who will be "Player 2". The first player to push down the 
 * navigation switch becomes "Player 1", and the other player automatically becomes "Player 2".
 * 
 * @return 1 if the player is the first to push the navigation button, indicating they are Player 1, 
 *         and 0 if not (meaning they are Player 2).
 */
bool player_determine(void) {
    bool player_number = 1;
    bool player_selected = 0;
    bool opponent_selected = 0;
    bool stop_loop = 0;  // Stop loop once players selected
    bool stop_display = 0;  // Stop displaying the message

    while (!stop_loop) {       
        pacer_wait();
        if (!stop_display) {
            tinygl_update();  // Continue to update display until both players are selected
        }
        navswitch_update();

        // Player 1 is the person that pushes in navswitch at the beginning
        if (navswitch_push_event_p(NAVSWITCH_PUSH) && !player_selected) {
            player_selected = 1;
            player_number = 1;
        }

        // Send signal to other player that you have selected player 1, making the other player 2
        if (player_selected && !opponent_selected) {
            ir_uart_putc('a');
            opponent_selected = 1;
        }

        // Checks if opponent has chosen what player they are
        if (ir_uart_read_ready_p()) {
            char ch = ir_uart_getc();
            if (ch == 'a') {
                opponent_selected = 1;
                player_selected = 1;
                player_number = 0;
                ir_uart_putc('b');
            }
            else if (ch == 'b') {
                opponent_selected = 1;
            }
        }

        // Stop updating the display if both players have been selected
        if (player_selected && opponent_selected) {
            stop_display = 1;  // Stop updating the display
            stop_loop = 1;  // Exit the loop to proceed with the game
        }
    }

    return player_number;
}
