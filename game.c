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
#include "game_logic.h"

#define ON 1
#define OFF 0
#define WELCOME "h"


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

int main(void) {
    initiation();
    display_text(WELCOME);
    bool is_player1 = player_determine();
    Ship_Placement placement;
    initialise_ship_placement(&placement);
    bool shot[HEIGHT][WIDTH] = {false};
    Shooting shot_hit;
    initialise_shot(&shot_hit);
    placement_of_ship(&placement, &shot_hit, SHIP_1, shot);
    placement_of_ship(&placement, &shot_hit, SHIP_2, shot);
    //we remove all of this variables adn kkep only the palecement and ship_1
    tinygl_clear();
    draw_block(&placement);
    tinygl_update(); 
    delay(1);
    tinygl_clear();

    // player1_turn = player1;
    game_logic(&shot_hit, shot, &placement,is_player1);

    

    return 0;
}
