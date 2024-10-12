/** 
 * @file    game_logic.c
 * @authors Katherine Irving Seguel, Tara Stevens
 * @date    14 October 2024
 * @brief   Contains the logic of the game, including functions each player 
 *          will perform based on their role. This file handles communication 
 *          between players, tracks hits, and checks if a ship has been hit or not and 
 *          who won or lost the game .
 */


#include "game_logic.h"

/** 
 * Variable that controls the game flow; the game continues while `has_a_winner` is false.
 */
static bool has_a_winner = false;
/** 
 * Counter for the number of successful hits received by the player.
 */
static int count_hit = 0; 
/** 
 * Tracks the number of distinct points occupied by the placed ships.
 */
static int distinct_point_place;
/** 
 * Tracks the current role of the player during the game.
 */
static Role_t current_role_ply;
/** 
 * Array storing the encoded letters representing ship locations on the matrix.
 */
static char placed_letter[5]={};
/** 
 * 2D array representing the matrix with character encoding for positions.
 */
static char alphabet_matrix[7][5] = {
    {'A', 'B', 'C', 'D', 'E'},
    {'F', 'G', 'h', 'I', 'J'},
    {'K', 'L', 'm', 'N', 'O'},
    {'P', 'Q', 'R', 'S', 'T'},
    {'U', 'V', 'W', 'X', 'Y'},
    {'Z', '1', '2', '3', '4'},
    {'9', '8', '7', '6', '5'}
};
/** 
 * funtion cheks if letter is in the array placed_letter
 * @param letter cahrachter tah trepresesnt a location 
 * @return 1 if it is inise the array else it will return 0.
 */
bool is_character_in_placed_letters(char letter) {
    for (int i = 0; i < distinct_point_place; i++) {
        if (placed_letter[i] == letter) {
            return true;
        }
    }
    return false;
}

/** 
 * Adds ship positions to the placed_letter array, tracking distinct points 
 * and ensuring no overlaps. Increments `distinct_point_place` as new points are added.
 * 
 * @param placement  Pointer to the Ship_Placement structure storing ship data.
 */

void add_shot(Ship_Placement* placement) {

    if (placement->first_ship.orientation == HORIZONTAL) { // if SHIP_1 is HORIZONTAL 
        placed_letter[0] = alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_1];
        placed_letter[1] =alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_2];
        placed_letter[2] =alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_3];
        distinct_point_place = 3;//increase counter of distinct point 
        
    } 
    if (placement->first_ship.orientation == VERTICAL) {// if SHIP_1 is VERTICAL 
        placed_letter[0] = alphabet_matrix[placement->first_ship.variable_location_1][placement->first_ship.none_variable];
        placed_letter[1] = alphabet_matrix[placement->first_ship.variable_location_2][placement->first_ship.none_variable];
        placed_letter[2] =alphabet_matrix[placement->first_ship.variable_location_3][placement->first_ship.none_variable];
        distinct_point_place = 3;//increase counter of distinct point 
    }
    if (placement->second_ship.orientation == VERTICAL) {// if SHIP_2 is VERTICAL 
        char first_point =alphabet_matrix[placement->second_ship.variable_location_1][placement->second_ship.none_variable];
        char second_point=alphabet_matrix[placement->second_ship.variable_location_2][placement->second_ship.none_variable];
        if (!is_character_in_placed_letters(first_point)) { //Check if it is already in the array if not we add
            placed_letter[distinct_point_place] = first_point;
            distinct_point_place+=1;//increase counter of distinct point 
        }
        if (!is_character_in_placed_letters(second_point)) { //Check if it is already in the array if not we add
            placed_letter[distinct_point_place] = second_point;
            distinct_point_place+=1;//increase counter of distinct point 
        }
        }

    if (placement->second_ship.orientation == HORIZONTAL) {// if SHIP_2 is HORIZONTAL 
        char first_point =alphabet_matrix[placement->second_ship.none_variable][placement->second_ship.variable_location_1];
        char second_point =alphabet_matrix[placement->second_ship.none_variable][placement->second_ship.variable_location_2];
        if (!is_character_in_placed_letters(first_point)) { //Check if it is already in the array if not we add
            placed_letter[distinct_point_place] = first_point;
            distinct_point_place+=1;//increase counter of distinct point 
        }
        if (!is_character_in_placed_letters(second_point)) { //Check if it is already in the array if not we add
            placed_letter[distinct_point_place] = second_point;
            distinct_point_place+=1;//increase counter of distinct point 
        }
    }
    
}
/** 
 * Checks if a shot hits one of the player's ships.
 * 
 * @param shot  Character representing the shot's location.
 * @return true if the shot is a hit, otherwise false.
 */
bool check_shot(char shot) {
    if (is_character_in_placed_letters(shot)) {
        count_hit += 1;
        return true;
    }
    return false;
}
/** 
 * Assigns the starting role for the player based on whether they are Player 1.
 * 
 * @param is_player1  Boolean indicating whether the player is Player 1.
 */

void give_role(bool is_player1) {
    if (is_player1) {
        current_role_ply = SENDER;
    } else {
        current_role_ply = RECEIVER;

    }
 }
/** 
 * Switches the current player's role between SENDER and RECEIVER.
 */
void switch_roles_during_game(void){
    if (current_role_ply == SENDER) {
        current_role_ply = RECEIVER;
    } else {
        current_role_ply = SENDER;
    } 
 }

/** 
 * Handles the actions of the sender player. The sender places a shot, sends it to the opponent, 
 * and processes the opponent's response. If the opponent acknowledges a hit or miss, 
 * the sender switches roles. The content of the received message will be displayed on the matrix, 
 * and the blue light will turn on while the player’s role is set to SENDER.
 * 
 * @param shot_hit  Pointer to the `Shooting` structure holding the shot data.
 * @param shot      2D array tracking the locations of fired shots.
 */
void sender_action(Shooting *shot_hit , bool shot[HEIGHT][WIDTH]) {
    led_set(LED1, ON);                              // Turn LED on
    shot_placement(shot_hit, shot);                 // Place shot
    char message = alphabet_matrix[shot_hit->row][shot_hit->col]; // Encode shot using the alphabet matrix
    if (ir_uart_write_ready_p()) { 
    ir_uart_putc(message); }
    bool message_received = false; 

    while (!message_received) {
        pacer_wait(); 
        if (ir_uart_read_ready_p()) {
            char received_char = ir_uart_getc();  
            if (received_char == HIT_CHARACTER) {   //Check content message is HIT
                display_text(HIT_MESSAGE);          // Display message in matrix


                if (ir_uart_write_ready_p()) {
                    ir_uart_putc(ACK);              //send ACK message
                }
                break;  
            }
            if (received_char == MISS_CHARACTER) {  //Check content message is MISS
                display_text(MISS_MESSAGE);         // Display message in matrix
                if (ir_uart_write_ready_p()) {
                    ir_uart_putc(ACK);              //send ACK message
                }
                break;  
            }
            if (received_char == WIN_CHARACTER) {   //Check content message is WIN_CAHARACTER
                display_text(WON_MESSAGE);          // Display message in matrix
                has_a_winner = true;
                break;

            }
        }
    }
    led_set(LED1, OFF);                             // Turn LED OFF
    switch_roles_during_game();                     // Switch roles
}

/** 
 * Manages the receiver's actions. Processes incoming shots and responds 
 * with a hit or miss message. If all ship points are hit, it sends a win message. 
 * Before switching roles, the receiver must receive an ACK message.
 */
void receiver_action(void) {
    bool has_received = false;
    while (!has_received) {
        pacer_wait();  
        if (ir_uart_read_ready_p()) {
            char received_char_2 = ir_uart_getc();
            if (received_char_2 != HIT_CHARACTER && received_char_2 != MISS_CHARACTER) {    //Make sure we are not reciving message we are sending 
            if (received_char_2 != ACK ){
                bool is_hit = check_shot(received_char_2);       // Check if recive shoot is a hit or a miss
                if (is_hit) {
                    if (distinct_point_place <= count_hit) {    // Check if all our ships have been hit
                        if (ir_uart_write_ready_p()) {
                            ir_uart_putc(WIN_CHARACTER);
                        }
                        display_text(LOSE_MESSAGE);
                        has_received = true;
                        has_a_winner = true;
                        break;

                    } else {
                        if (ir_uart_write_ready_p()) {
                            ir_uart_putc(HIT_CHARACTER);        //Send hit message
                        }
                    }
                } else if(!is_hit) {
                    if (ir_uart_write_ready_p()) {
                        ir_uart_putc(MISS_CHARACTER);         //Send miss message
                    }
                }
            }  
            if (received_char_2 == ACK ) { 
                has_received = true;
                break;    
            } 
            }
            
        } 
    }
    switch_roles_during_game();         // Switch roles
}

/** 
 * Controls the main game logic, managing roles and turns between players until there is a winner.
 * 
 * @param shot_hit   Pointer to the Shooting structure holding shot data.
 * @param shot       2D array tracking fired shots.
 * @param placement  Pointer to the Ship_Placement structure storing ship data.
 * @param is_player1 Boolean indicating whether the player is Player 1.
 */
void game_logic (Shooting *shot_hit, bool shot[HEIGHT][WIDTH], Ship_Placement* placement,bool is_player1) {
    give_role(is_player1);
    add_shot(placement);

    while (!has_a_winner) {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        if (current_role_ply == SENDER) {
            sender_action(shot_hit, shot);
        } 
        
        else if (current_role_ply == RECEIVER) {
            receiver_action();
        }
    }

}