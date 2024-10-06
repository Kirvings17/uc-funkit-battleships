#ifndef PLACESHIP_H
#define PLACESHIP_H

#include <stdint.h>
#include <stdbool.h>
#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include <avr/io.h>


#define PACER_RATE 500
#define MESSAGE_RATE 10
#define WIDTH 5
#define HEIGHT 7
#define EMPTY_F 16 

typedef struct {
    uint8_t row;
    uint8_t col;
} Shotting_done;

typedef struct {
    uint8_t col_one;
    uint8_t col_two;
    uint8_t col_three;
    uint8_t row;
} First_Ship;

typedef struct {
    uint8_t row_one;
    uint8_t row_two;
    uint8_t col;
} Second_Ship;

typedef struct {
    First_Ship first_ship;
    Second_Ship second_ship;
} Ship_Placement;
bool is_point_been_placed(uint8_t row_shoot, uint8_t col_shoot, bool shotting[HEIGHT][WIDTH]);
void save_location_shoot(uint8_t row, uint8_t col, bool shotting[HEIGHT][WIDTH]);
void draw_all_points(bool shotting[HEIGHT][WIDTH]);
void update_point(void);
void placed_point(bool shotting[HEIGHT][WIDTH], Shotting_done* missil);


void save_location_structure(Ship_Placement *placement, uint8_t row, uint8_t col);
void draw_block(const Ship_Placement *placement);
void update_block(uint8_t size);
bool placement_of_ship(bool ship_is_horizontal, uint8_t size, Ship_Placement *placement);
void initialize_ship_placement(Ship_Placement *placement);

#endif 
