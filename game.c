/** @file    game.c
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Main file for running Battleship game
*/

#include "place_ship.h"
#include "determine_player.h"
#include "letter_display.h"
#include "missile_placement.h"
#include "led.h"

#define ON 1
#define OFF 0
typedef enum {SENDER, RECEIVER} Role_t;
static bool player1;
static bool player1_turn;
static bool has_a_winner = false;
static int count_hit = 0; 
static int distinct_point_place = 5;
static Role_t current_role_ply;


char placed_letter[5]={}


char alphabet_matrix[7][5] = {
    {'A', 'B', 'C', 'D', 'E'},
    {'F', 'G', 'h', 'I', 'J'},
    {'K', 'L', 'm', 'N', 'O'},
    {'P', 'Q', 'R', 'S', 'T'},
    {'U', 'V', 'W', 'X', 'Y'},
    {'Z', '1', '2', '3', '4'},
    {'9', '8', '7', '6', '5'}
};
typedef struct {
    uint8_t row;
    uint8_t col;
} Shot_response;
bool is_character_in_placed_letters(char letter) {
    for (int i = 0; i < distinct_point_place; i++) {
        if (placed_letter[i] == letter) {
            return true;
        }
    }
    return false;
}

void add_shot(Ship_Placement* placement) {


    
    if (placement->first_ship.orientation == HORIZONTAL) {
        placed_letter[0] = alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_1];
        placed_letter[1] =alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_2];
        placed_letter[2] =alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_3];
        distinct_point_place = 3;
        
    } 
    if (placement->first_ship.orientation == VERTICAL) {
        placed_letter[0] = alphabet_matrix[placement->first_ship.variable_location_1][placement->first_ship.none_variable];
        placed_letter[1] = alphabet_matrix[placement->first_ship.variable_location_2][placement->first_ship.none_variable];
        placed_letter[2] =alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_3];
        distinct_point_place = 3;
    }
    if (placement->second_ship.orientation == HORIZONTAL) {
        char first_point =alphabet_matrix[placement->second_ship.variable_location_1][placement->second_ship.none_variable];
        char second_point=alphabet_matrix[placement->second_ship.variable_location_2][placement->second_ship.none_variable];
        if (!is_character_in_placed_letters(first_point)) {
            placed_letter[distinct_point_place] = first_point;
            distinct_point_place+=1;
        }
        if (!is_character_in_placed_letters(second_point)) {
            placed_letter[distinct_point_place] = second_point;
            distinct_point_place+=1;
        }
        }

    if (placement->second_ship.orientation == VERTICAL) {
        char first_point =alphabet_matrix[placement->second_ship.none_variable][placement->second_ship.variable_location_1];
        char second_point =alphabet_matrix[placement->second_ship.none_variable][placement->second_ship.variable_location_1];
        if (!is_character_in_placed_letters(first_point)) {
            placed_letter[distinct_point_place] = first_point;
            distinct_point_place+=1;
        }
        if (!is_character_in_placed_letters(second_point)) {
            placed_letter[distinct_point_place] = second_point;
            distinct_point_place+=1;
        }
    }
    
    
}

bool check_shot(char shot , Ship_Placement* placement) {
    bool did_it_hit = false;
    if (is_character_in_placed_letters(shot)) {
        did_it_hit=true;
    }
    if (did_it_hit) {
        count_hit += 1;
    }
    return did_it_hit;
}



 void give_role(void) {
    if (player1) {
        current_role_ply = SENDER;
    } else {
        current_role_ply = RECEIVER;
    }
 }

void switch_roles_during_game(void){
    if (current_role_ply == SENDER) {
        current_role_ply = RECEIVER;
    } else {
        current_role_ply = SENDER;
    } 
 }

 void sender_action(Shooting *shot_hit , bool shot[HEIGHT][WIDTH]) {
    led_set(LED1, ON);
    shot_placement(shot_hit, shot);
    char message = alphabet_matrix[shot_hit->row][shot_hit->col];
    if (ir_uart_write_ready_p()) {
        ir_uart_putc(message);
        }
    uint16_t time_waited = 0; 
    bool message_received = false; 

    while (!message_received) {
        pacer_wait(); 
        if (ir_uart_read_ready_p()) {
            char received_char = ir_uart_getc();  
            if (received_char == 'H') { 
                display_text("HIT");
                if (ir_uart_write_ready_p()) {
                    ir_uart_putc('@');
                }
                break;  
            }
            if (received_char == 'M') {  
                display_text("MISS");
                if (ir_uart_write_ready_p()) {
                    ir_uart_putc('@');
                }
                break;  
            }
            if (received_char == 'W') {
                display_text("CONGRATULATION YOU WIN");
                has_a_winner = true;
                break;

            }
        }
    }
    led_set(LED1, OFF);
    switch_roles_during_game();
}

void receiver_action(Ship_Placement* placement) {
    bool has_received = false;
            
    while (!has_received) {
        pacer_wait();  
        if (ir_uart_read_ready_p()) {
            char received_char_2 = ir_uart_getc(); 
            if (received_char_2 != '@'){
                bool is_hit = check_shot(received_char_2, placement);
                if (is_hit) {
                    if (distinct_point_place <= count_hit) {
                        if (ir_uart_write_ready_p()) {
                            ir_uart_putc('W');
                        }
                        display_text("GAME OVER YOU LOST");
                        has_received = true;
                        has_a_winner = true;
                        break;

                    } else {
                        if (ir_uart_write_ready_p()) {
                            ir_uart_putc('H');
                        }
                    }
                } else if(!is_hit) {
                    if (ir_uart_write_ready_p()) {
                        ir_uart_putc('M');
                    }
                }
            }  
            if (received_char_2 == '@') {
                has_received = true;
                break;    
            } 
            
        } 
    }
    switch_roles_during_game();
            

}
void game_logic (Shooting *shot_hit, bool shot[HEIGHT][WIDTH], Ship_Placement* placement) {
    give_role(); 

    while (!has_a_winner) {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        if (current_role_ply == SENDER) {
            sender_action(shot_hit, shot);
        } 
        
        else if (current_role_ply == RECEIVER) {
            receiver_action(placement);
        }
    }

}

void delay(int time) {
    uint16_t loop_count = 0;
    uint16_t loop_time = time * (PACER_RATE * DELAY_VALUE);
    pacer_wait();
    while (loop_count < loop_time) {
        pacer_wait();
        tinygl_update(); 
        loop_count++;
    }
}

int main(void) {
    system_init();
    // button_init();
    navswitch_init();
    led_init();
    led_set(LED1, OFF);
    tinygl_init(PACER_RATE);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_font_set(&font5x7_1);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    ir_uart_init();
    pacer_init(PACER_RATE);

    char* message = "1";
    display_text(message);
    player1 = player_determine();

    Ship_Placement placement;
    initialise_ship_placement(&placement);
    bool shot[HEIGHT][WIDTH] = {false};
    Shooting shot_hit;
    initialise_shot(&shot_hit);

    if (placement_of_ship(&placement, &shot_hit, SHIP_1, shot)) {
        placement_of_ship(&placement, &shot_hit, SHIP_2, shot);
    } 
    //we remove all of this variables adn kkep only the palecement and ship_1
    tinygl_clear();
    draw_block(&placement);
    tinygl_update(); 
    delay(1);
    tinygl_clear();

    player1_turn = player1;
    game_logic(&shot_hit, shot, &placement);

    

    return 0;
}
