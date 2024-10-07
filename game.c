#include "placeship.h"
#include "determine_player.h"
static bool player1;
static bool player1_turn;
static bool has_a_winner = false;
static bool shot_taken = false;
static int counthit = 0; 
typedef enum { SENDER, RECEIVER} role_t;
typedef struct {
    uint8_t row;
    uint8_t col;
} Shot_response;

void displaytext(char* text) {
    tinygl_text(text);
    uint16_t loop_count = 0;
    bool should_loop = true;

    while (loop_count<1000) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (PIND & (1 << 7)) {
            should_loop = false;
        }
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
    DDRC |= (1 << 2);  // Set pin 2 of port C as output
    navswitch_init();
    tinygl_init(PACER_RATE);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_font_set(&font5x7_1);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    ir_uart_init();
    pacer_init(PACER_RATE);

    char* message = "WELCOME TO BATTLESHIP";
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

    role_t role;

    if (player1) {
        role= SENDER;
    } else {
        role= RECEIVER;
        
    }
    player1_turn = player1;

    while (1) {
    pacer_wait();    
    tinygl_update(); 
    navswitch_update();  

    if (role == SENDER) {
        placed_point(shoot, &shotting);
        ir_uart_putc('S'); 
        while (role == SENDER) {
            if (ir_uart_read_ready_p()) {
                char received_char = ir_uart_getc();  
                if (received_char == 'A') {
                    display_character('A');
                    role = RECEIVER;
                }
            }
        }
    } else if (role == RECEIVER) {
        if (ir_uart_read_ready_p()) {
            char received_char = ir_uart_getc();  

            if (received_char == 'S') {
                display_character(received_char);
                ir_uart_putc('A');
                role = SENDER;
            }
        }
    }
}


    return 0;
}

