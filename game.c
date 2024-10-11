#include "placeship.h"
#include "determine_player.h"
#include "letterdisplay.h"
#include "missile_placement.h"
#include "led.h"



static bool player1;
static bool player1_turn;
static bool has_a_winner = false;
static int counthit = 0; 
static int distinct_point_place = 5;

typedef enum { SENDER, RECEIVER } role_t;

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

bool check_shoot(char shoot , Ship_Placement* placement) {
    bool did_it_hit=false;
    
    if (placement->first_ship.orientation == HORIZONTAL) {
        if ((alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_1] == shoot) ||
        (alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_2] == shoot) ||
        (alphabet_matrix[placement->first_ship.none_variable][placement->first_ship.variable_location_3] == shoot) ) {
            did_it_hit=true;
        }
    } 
    if (placement->first_ship.orientation == VERTICAL) {
        if ((alphabet_matrix[placement->first_ship.variable_location_1][placement->first_ship.none_variable] == shoot) ||
        (alphabet_matrix[placement->first_ship.variable_location_2][placement->first_ship.none_variable] == shoot) ||
        (alphabet_matrix[placement->first_ship.variable_location_3][placement->first_ship.none_variable] == shoot) ) {
            did_it_hit=true;
        }
    }
    if (placement->second_ship.orientation == VERTICAL) {
        if ((alphabet_matrix[placement->second_ship.variable_location_1][placement->second_ship.none_variable] == shoot) ||
        (alphabet_matrix[placement->second_ship.variable_location_2][placement->second_ship.none_variable] == shoot)) {
            did_it_hit=true;
        }

    } 
    if (placement->second_ship.orientation == VERTICAL) {
        if ((alphabet_matrix[placement->second_ship.none_variable][placement->second_ship.variable_location_1] == shoot) ||
        (alphabet_matrix[placement->second_ship.none_variable][placement->second_ship.variable_location_1] == shoot)) {
            did_it_hit=true;
        }
    }
    if (did_it_hit) {
        counthit+=1;
    }
    return did_it_hit;
}
 void give_role(role_t *role) {
    if (player1) {
        *role= SENDER;
    } else {
        *role= RECEIVER;
    }
 }



void delay(int time) {
    uint16_t loop_count = 0;
    uint16_t loop_time = time * (PACER_RATE * DELAY_VALUE);
    
    while (loop_count < loop_time) {
        pacer_wait();
        tinygl_update(); 
        loop_count++;
    }
}

int main(void) {
    system_init();
    button_init();
    led_init();
    led_set (LED1, 0);
    tinygl_init(PACER_RATE);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_font_set(&font5x7_1);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    ir_uart_init();
    pacer_init(PACER_RATE);

    char* message = "1";
    displaytext(message);
    player1 = player_determine();

    Ship_Placement placement;
    initialize_ship_placement(&placement);
    bool shoot[HEIGHT][WIDTH] = {false};
    Shootting shott_hit;
    initialize_shoot(&shott_hit);

    if (placement_of_ship(&placement,&shott_hit,SHIP_1,shoot)) {
        placement_of_ship(&placement,&shott_hit,SHIP_2,shoot);
    } 
    //we remove all of this variables adn kkep only the palecement and ship_1
    tinygl_clear();
    draw_block(&placement);
    tinygl_update(); 
    delay(1);
    tinygl_clear();

    role_t role;
    give_role(&role);

    player1_turn = player1;

    char received_char = 0; 
    int count = 0;

    while (!has_a_winner) {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        if (role == SENDER) {
            led_set(LED1, 1);

            placement_shoot(&shott_hit,shoot);
            char message = alphabet_matrix[shott_hit.row][shott_hit.col];
            if (ir_uart_write_ready_p()) {
                ir_uart_putc(message);
                }
            uint16_t time_waited = 0; 
            bool message_received = false; 

            while (!message_received) {
                pacer_wait(); 
                if (ir_uart_read_ready_p()) {
                    received_char = ir_uart_getc();  
                    if (received_char == 'H') { 
                        displaytext("HIT");
                        // delay(1);
                        if (ir_uart_write_ready_p()) {
                            ir_uart_putc('@');
                        }
                        // delay(0.9);
                        break;  
                    }
                    if (received_char == 'M') {  
                        displaytext("MISS");
                        if (ir_uart_write_ready_p()) {
                            ir_uart_putc('@');
                        }
                        break;  
                    }
                    if (received_char == 'W') {
                        displaytext("CONGRATULATION YOU WIN");
                        has_a_winner = true;
                        break;

                    }
                }
            }
            led_set (LED1, 0);
            role = RECEIVER; 
        } 
        
        else if (role == RECEIVER) {
            bool has_received = false;
            
            while (!has_received ) {
                pacer_wait();  
                if (ir_uart_read_ready_p()) {
                    char received_char_2 = ir_uart_getc(); 
                   
                    if (received_char_2 != '@'){

                        bool x= check_shoot(received_char_2 , &placement);
                        if (x) {
                            if (distinct_point_place<=counthit) {
                                if (ir_uart_write_ready_p()) {
                                    ir_uart_putc('W');
                                }
                                displaytext("GAME OVER YOU LOST");
                                has_received = true;
                                has_a_winner = true;
                                break;
                            } else {
                                 if (ir_uart_write_ready_p()) {
                                    ir_uart_putc('H');
                                }
                            }
                            }
                            else if(!x) {
                                if (ir_uart_write_ready_p()) {
                                    ir_uart_putc('M');
                                }
                            }
                        }  
                        //hola//
                    if (received_char_2 == '@')
                    {
                        has_received = true;
                        break;    
                    } 
                    
                } 
            }
            role = SENDER; 
            
        }
    }

    return 0;
}
