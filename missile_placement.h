/** @file    missle_placement.h
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Determines and saves the position of the shots fired
*/

#ifndef MISSILE_PLACEMENT_H
#define MISSILE_PLACEMENT_H

#include <stdint.h>
#include <stdbool.h>
#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include <avr/io.h>
#include "place_ship.h"

void draw_all_points(bool shooting[HEIGHT][WIDTH]);
bool has_point_been_placed(uint8_t row_shot, uint8_t col_shot, bool shooting[HEIGHT][WIDTH]);
void save_shot_location(uint8_t row, uint8_t col, bool shooting[HEIGHT][WIDTH]);
void shot_placement(Shooting *shot, bool shooting[HEIGHT][WIDTH]) ;
void update_shot(void);

#endif