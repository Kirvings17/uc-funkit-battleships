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

typedef enum { SENDER, RECEIVER } role_t;

char alphabet_matrix[7][5] = {
    {'A', 'B', 'C', 'D', 'E'},
    {'F', 'G', 'H', 'I', 'J'},
    {'K', 'L', 'M', 'N', 'O'},
    {'P', 'Q', 'R', 'S', 'T'},
    {'U', 'V', 'W', 'X', 'Y'},
    {'Z', '1', '2', '3', '4'},
    {'9', '8', '7', '6', '5'}
};

typedef struct {
    uint8_t row;
    uint8_t col;
} Shot_response;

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

    // Start communication
    while (1) {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        if (role == SENDER) {
            placed_point(shoot, &shotting);
            char message = alphabet_matrix[shotting.row][shotting.col];
            ir_uart_putc('*');
            
            uint16_t time_waited = 0; 

            while (role == SENDER) {
                if (ir_uart_read_ready_p()) {
                    char received_char = ir_uart_getc();
                    if (received_char == 'A') {
                        ir_uart_putc(message); 
                        display_character('D');
                        time_waited = 0; 
                    } else if (received_char == 'H') {
                        displaytext("HIT");
                        ir_uart_putc('K');
                        break;  
                    }
                }

                
                pacer_wait();
                time_waited++;

            
                if (time_waited >= TIMEOUT_PERIOD) {
                    ir_uart_putc(message);  /
                    time_waited = 0;  
                }
            }
            role = RECEIVER; 
        } else if (role == RECEIVER) {
            if (ir_uart_read_ready_p()) {
                char received_char = ir_uart_getc();

                if (received_char == '*') {
                    display_character(received_char);
                    ir_uart_putc('A'); 
                    pass = 'S';
                } else if (received_char != 'K' && pass == 'S') {
                    ir_uart_putc('H'); 
                } else if (received_char == 'K' && pass == 'S') {
                    display_character(received_char);
                    pass = 'Q';
                    role = SENDER;
                }
            }
        }
    }
    return 0;
}
