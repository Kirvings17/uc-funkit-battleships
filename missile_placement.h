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
#include "placeship.h"

void draw_all_points(bool shotting[HEIGHT][WIDTH]);
bool is_point_been_placed(uint8_t row_shoot, uint8_t col_shoot, bool shotting[HEIGHT][WIDTH]);
void save_location_shoot(uint8_t row, uint8_t col, bool shotting[HEIGHT][WIDTH]);
void placement_shoot(Shootting *shoot, bool shotting[HEIGHT][WIDTH]) ;
void update_shoot();

#endif