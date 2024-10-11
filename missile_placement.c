
#include "missile_placement.h"
#include "placeship.h"
static uint8_t row= 0;
static uint8_t col=0;

void draw_all_points(bool shotting[HEIGHT][WIDTH]) {
    for (int row =0;row<HEIGHT;row++) {
        for (int col =0;col<WIDTH;col++) {
            if (shotting[row][col]) {
                tinygl_point_t point = {col, row};
                tinygl_draw_point(point, 1);
            }
        }
    }
}
bool is_point_been_placed(uint8_t row_shoot, uint8_t col_shoot, bool shotting[HEIGHT][WIDTH]) {
    return shotting[row_shoot][col_shoot];
}

void save_location_shoot(uint8_t row, uint8_t col, bool shotting[HEIGHT][WIDTH]) {
    shotting[row][col]=true; 
}

void placement_shoot(Shootting *shoot, bool shotting[HEIGHT][WIDTH]) {
    Orientation orientation_p;
    uint8_t size;
    col=0;
    row=0;
    orientation_p = shoot->orientation;
    size = SHOOT_SIZE; 
    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            if (!is_point_been_placed(row, col, shotting)) {
                save_location_shoot(row, col, shotting);
                draw_all_points(shotting);
                exit_loop = true;  
                shoot->row = row;
                shoot->col = col;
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
        draw_all_points(shotting);
        update_shoot();
    }
}


void update_shoot() {
        tinygl_point_t point={col, row};
        tinygl_draw_point(point, 1);
}
    