#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "place_ship.h"
#include "missile_placement.h"
#include "led.h"
#include "determine_player.h"
#include "tinygl.h"
#include "letter_display.h"
// #include <stdint.h>

#define ON 1
#define OFF 0
typedef enum {
    SENDER,
    RECEIVER}Role_t;
    typedef struct {
    uint8_t row;
    uint8_t col;
} Shot_response;
bool is_character_in_placed_letters(char letter);
void add_shot(Ship_Placement* placement) ;
bool check_shot(char shot);
void give_role(bool is_player1);
void switch_roles_during_game(void);
void sender_action(Shooting *shot_hit , bool shot[HEIGHT][WIDTH]);
void receiver_action(void);
void game_logic (Shooting *shot_hit, bool shot[HEIGHT][WIDTH], Ship_Placement* placement, bool is_player1) ;
#endif 