#include "placeship.h"
#include "determine_player.h"
#include <string.h>
#define DELAY_VALUE 5/4
#define TIMEOUT_PERIOD 500  // Represents 0.5 seconds at a 1ms pacer rate

static bool player1;
static bool player1_turn;
static bool has_a_winner = false;
static bool shot_taken = false;
static int counthit = 0; 
static int distinct_point_place = 4;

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
    // Check if the shot hits any part of the ships
    if ((alphabet_matrix[placement->first_ship.row][placement->first_ship.col_one] == shoot) ||
        (alphabet_matrix[placement->first_ship.row][placement->first_ship.col_two] == shoot) ||
        (alphabet_matrix[placement->first_ship.row][placement->first_ship.col_three] == shoot) ||
        (alphabet_matrix[placement->second_ship.row_one][placement->second_ship.col] == shoot) ||
        (alphabet_matrix[placement->second_ship.row_two][placement->second_ship.col] == shoot)) {
        counthit+=1;
        return true;
    }
    return false;
}

void displaytext(char* text) {
    tinygl_text(text);
    uint16_t loop_count = 0;
    uint16_t loop_time = strlen(text) * (PACER_RATE * DELAY_VALUE);
    
    while (loop_count < loop_time) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        loop_count++;
    }
    tinygl_clear();
    tinygl_update();
}

void delay(int time) {
    // tinygl_text(text);
    uint16_t loop_count = 0;
    uint16_t loop_time = time * (PACER_RATE * DELAY_VALUE);
    
    while (loop_count < loop_time) {
        pacer_wait();
        loop_count++;
    }
    // tinygl_clear();
    // tinygl_update();
}
void display_character(char character) {
    char buffer[2];
    buffer[0] = character;
    buffer[1] = '\0';
    displaytext(buffer);
}

int main(void) {
    system_init();
    DDRC |= (1 << 2); 
    navswitch_init();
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

    // Place the ships for the game
    if (placement_of_ship(1, 3, &placement)) {
        placement_of_ship(0, 2, &placement);
    }

    tinygl_clear();
    draw_block(&placement);

    bool shoot[HEIGHT][WIDTH] = {false};
    Shotting_done shotting = {0};

    role_t role = player1 ? SENDER : RECEIVER;
    player1_turn = player1;
    char pass = 'Q';

    char received_char = 0; // Declare outside the loop
    int count = 0;

    while (!has_a_winner) {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        if (role == SENDER) {
            PORTC |= (1 << 2);  // Signal LED or action for SENDER
            placed_point(shoot, &shotting);
            char message = alphabet_matrix[shotting.row][shotting.col];
            ir_uart_putc(message);
            uint16_t time_waited = 0; 
            bool message_received = false;  // Flag to check if message is received

            while (!message_received) {
                pacer_wait();  // Maintain pacing

                if (ir_uart_read_ready_p()) {
                    received_char = ir_uart_getc();  // Receive response
                    if (received_char == 'H') {  // Check for HIT response
                        displaytext("HIT");
                        delay(1);
                        ir_uart_putc('@');
                        delay(0.9);
                        break;  // Set flag to indicate message received
                     // Switch role only after HIT is received
                    }
                    if (received_char == 'M') {  // Check for HIT response
                        displaytext("MISS");
                        delay(1);
                        ir_uart_putc('@');
                        
                        break;  // Set flag to indicate message received
                     // Switch role only after HIT is received
                    }
                    if (received_char == 'W') {
                        displaytext("CONGRATULATION YOU WIN");
                        has_a_winner = true;
                        break;

                    }
                }
            }
            

            PORTC &= ~(1 << 2);  // Turn off signal
            role = RECEIVER; 
        } 
        
        else if (role == RECEIVER) {
            // Wait to receive the message from SENDER
            bool has_received = false;
            
            while (!has_received ) {
                pacer_wait();  // Maintain pacing
                if (ir_uart_read_ready_p()) {
                    char received_char_2 = ir_uart_getc();  // Receive message
                    if (received_char_2 != 'H' && received_char_2 !='M'){
                        if (received_char_2 != '@' ){
                            bool x= check_shoot(received_char_2 , &placement);
                            if (x) {
                            if (distinct_point_place<=counthit) {
                                ir_uart_putc('W');
                                displaytext("GAME OVER YOU LOST");
                                has_received = true;
                                has_a_winner = true;
                                break;
                            } else {
                                ir_uart_putc('H');
                            }
                            }
                            else if(!x) {ir_uart_putc('M');}}  // Send HIT response
                    if (received_char_2 == '@')
                    {
                        has_received = true;
                        break;    
                    } 
                    } 
                } 
            }
            role = SENDER; 
        }
    }

    return 0;
}
