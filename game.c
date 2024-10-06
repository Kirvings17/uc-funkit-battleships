#include "placeship.h"
#include "determine_player.h"
static bool player1;

void displaytext(char* text) {

    tinygl_text(text); 
    uint16_t loop_count = 0;
    bool should_loop= true;

    while (should_loop) {
        pacer_wait();
        tinygl_update(); 
        navswitch_update(); 
        // if(navswitch_push_event_p(NAVSWITCH_PUSH)) {
        //     player1 = true;
        //     should_loop =false;
        // } if (PIND & (1<<7)) {
        //     player1=false;
        //     should_loop =false;
        // }
        loop_count++;
    }
    tinygl_clear();
    tinygl_update();

}

int main(void) {
    system_init();
    DDRC|= (1<<2);
    navswitch_init();
    tinygl_init(PACER_RATE);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_font_set(&font5x7_1);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    navswitch_init ();
    ir_uart_init ();
    pacer_init(PACER_RATE);
    player1 = player_determine ();
    // char* message = "WELCOME TO BATTLESHIP";
    // displaytext(message);
    
    Ship_Placement placement;
    initialize_ship_placement(&placement);

    
    if (placement_of_ship(1, 3, &placement)){
    placement_of_ship(0, 2, &placement);
    }

    tinygl_clear();
    draw_block(&placement);

    uint16_t loop_count = 0;
    while (loop_count < 800) {
        pacer_wait();
        tinygl_update(); 
        loop_count++;
    }

    tinygl_clear();
    tinygl_update(); 

    if (player1) {
        displaytext("1");
    } else if (!player1) {
        displaytext("2");
    }

    return 0;
}



