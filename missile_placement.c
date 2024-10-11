/** @file    missle_placement.c
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Determines and saves the position of the shots fired
*/

#include "missile_placement.h"
#include "place_ship.h"
static uint8_t row = 0;
static uint8_t col =0;

void draw_all_points(bool shooting[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            if (shooting[row][col]) {
                tinygl_point_t point = {col, row};
                tinygl_draw_point(point, 1);
            }
        }
    }
}
bool has_point_been_placed(uint8_t row_shot, uint8_t col_shot, bool shooting[HEIGHT][WIDTH]) {
    return shooting[row_shot][col_shot];
}

void save_shot_location(uint8_t row, uint8_t col, bool shooting[HEIGHT][WIDTH]) {
    shooting[row][col] = true; 
}

void shot_placement(Shooting *shot, bool shooting[HEIGHT][WIDTH]) {
    Orientation orientation_p;
    uint8_t size;
    col = 0;
    row = 0;
    orientation_p = shot->orientation;
    size = SHOT_SIZE; 
    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            if (!has_point_been_placed(row, col, shooting)) {
                save_shot_location(row, col, shooting);
                draw_all_points(shooting);
                exit_loop = true;  
                shot->row = row;
                shot->col = col;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
            if (row < (HEIGHT - 1)) {
                row++;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_EAST)) {
            if (col < (WIDTH - 1)) {
                col++;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_WEST)) {
            if (col > 0) {
                col--;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
            if (row > 0) {
                row--;
            }
        }
        tinygl_clear();
        draw_all_points(shooting);
        update_shot();
    }
}


void update_shot(void) {
        tinygl_point_t point = {col, row};
        tinygl_draw_point(point, 1);
}
    