#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include <avr/io.h>
#include <stdint.h>

#define PACER_RATE 500
#define MESSAGE_RATE 10
#define WIDTH 5
#define HEIGHT 7
#define NULL 16

static uint8_t row = 0;
static uint8_t col = 1;
static bool horizontal;

typedef struct  {
    uint8_t col_one;
    uint8_t col_two;
    uint8_t col_three;
    uint8_t row;
} First_Ship;

typedef struct  {
    uint8_t row_one;
    uint8_t row_two;
    uint8_t col;
} Second_Ship;

typedef struct {
    First_Ship first_ship;
    Second_Ship second_ship; 
} Ship_Placement;

void save_location_structure(Ship_Placement*placement, uint8_t row, uint8_t col) {
    if (horizontal) {
        placement->first_ship.col_one = (col-1);
        placement->first_ship.col_two = col;
        placement->first_ship.col_three = (col+1);
        placement->first_ship.row = row;
    } else {
        placement->second_ship.row_one=row-1;
        placement->second_ship.row_two=row;
        placement->second_ship.col= row;
        }
}

void draw_block(const Ship_Placement *placement) {
    if (placement->first_ship.row != NULL) {
        tinygl_point_t point_1 = { placement->first_ship.col_one,placement->first_ship.row};
        tinygl_draw_point(point_1, 1);
        tinygl_point_t point_2 = {placement->first_ship.col_two,placement->first_ship.row};
        tinygl_draw_point(point_2, 1);
        tinygl_point_t point_3 = {placement->first_ship.col_three,placement->first_ship.row};
        tinygl_draw_point(point_3, 1);}
    if (placement->second_ship.col!= NULL) {
        tinygl_point_t point_t1 = { placement->second_ship.col,placement->second_ship.row_one};
        tinygl_draw_point(point_t1, 1);
        tinygl_point_t point_t2 = {placement->second_ship.col,placement->second_ship.row_two};
        tinygl_draw_point(point_t2, 1);
        }

    }


void update_block(uint8_t size) {
    if (horizontal) {
        for (int col_offset = 0; col_offset < size; col_offset++) {
            int col_n = col + col_offset - 1; 
            if (col_n >= 0 && col_n < WIDTH) {
                tinygl_point_t point = {col_n, row};
                tinygl_draw_point(point, 1);
            }
        }
    } else {
        for (int row_offset = 0; row_offset < size; row_offset++) {
            int row_n = row + row_offset - 1; 
            if (row_n >= 0 && row_n < HEIGHT) {
                tinygl_point_t point = {col, row_n};
                tinygl_draw_point(point, 1);
            }
        }
    }
}


bool placement_of_ship(bool ship_is_horizontal, uint8_t size, Ship_Placement *placement) {
    if (ship_is_horizontal) {
        row = 0;
        col = 1;
    } else {
        row = 1;
        col = 0;
    }
    horizontal = ship_is_horizontal;

    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            exit_loop = true;
            save_location_structure(placement, row, col);
            draw_block(placement);
            return true;
            
        }
        if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
            if (horizontal && row > 0) {
                row--; 
            } else if (!horizontal && row > 1) {
                row--; 
            } 
        } 
        if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
            if (horizontal && row < (HEIGHT - 1)) {
                row++; 
            } else if (!horizontal && row < (HEIGHT - 1)) {
                row++; 
            } 
        }

        // Move Right (East)
        if (navswitch_push_event_p(NAVSWITCH_EAST)) {
            if (horizontal && col < (WIDTH - 2)) {
                col++; 
            } else if (!horizontal && col < (WIDTH)) {
                col++; 
            } 
        }

        if (navswitch_push_event_p(NAVSWITCH_WEST)) {
            if (horizontal && col > 1) {
                col--; 
            } else if (!horizontal && col >0) {
                col--; 
            } 
        }

        tinygl_clear();
        draw_block(placement);
        update_block(size);
    }
    return false;
}

void initialize_ship_placement(Ship_Placement *placement) {
    placement->first_ship.col_one = NULL;
    placement->first_ship.col_two = NULL;
    placement->first_ship.col_three = NULL;
    placement->first_ship.row = NULL;

    placement->second_ship.row_one = NULL;
    placement->second_ship.row_two = NULL;
    placement->second_ship.col = NULL;
}

int main(void) {
    system_init();
    navswitch_init();
    tinygl_init(PACER_RATE);
    tinygl_text_speed_set(MESSAGE_RATE);

    Ship_Placement placement;
    initialize_ship_placement(&placement);

    pacer_init(PACER_RATE);
    
    if (placement_of_ship(1, 3, &placement)){
    placement_of_ship(0, 2, &placement);
    }

    tinygl_clear();
    draw_block(&placement);

    while (1) {
        pacer_wait();
        tinygl_update();
    }

    return 0;
}


