#include "placeship.h"
#include "determine_player.h"
static bool player1;
static bool player1_turn;
static bool has_a_winner = false;
static bool shot_taken = false;
static int counthit = 0;

typedef struct {
    uint8_t row;
    uint8_t col;
} Shot_response;

void displaytext(char* text) {
    tinygl_text(text);
    uint16_t loop_count = 0;
    bool should_loop = true;

    while (should_loop) {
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

    // Determine starting player
    player1_turn = player1;

    while (!has_a_winner) {
        if (player1_turn) {
            if (!shot_taken) {
                placed_point(shoot, &shotting);
                ir_uart_putc("send");     
                shot_taken = true;
            }
        } else {
            // Handle shot from opponent
            if (ir_uart_read_ready_p()) {
                shotting.row = ir_uart_getc(); 
                displaytext("recive");  // Receive row
                player1_turn = !player1_turn;  // Switch turn to player 1
            }
        }
        if (shot_taken && ir_uart_read_ready_p()) {
            char response = ir_uart_getc();
            displaytext("response");
  
            if (has_a_winner) {
                break;
            } else {
                player1_turn = !player1_turn; 
            }

            shot_taken = !shot_taken;
        }
        tinygl_update();
        pacer_wait();
    }

    return 0;
} 
