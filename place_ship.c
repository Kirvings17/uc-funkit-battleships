/** @file    place_ship.c
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Determines and saves the position of 2 ships
*/

#include "place_ship.h"

// Define the size constants for clarity

static uint8_t row = 0;
static uint8_t col = 0;
bool button_last_state = false;


// save the location of ships 
void save_structure_location(Ship_Placement *placement, Object type, uint8_t row, uint8_t col) {
    if (type == SHIP_1) {
        if (placement->first_ship.orientation == HORIZONTAL) {
            placement->first_ship.variable_location_1 = col-1;
            placement->first_ship.variable_location_2 = col;
            placement->first_ship.variable_location_3 = col + 2;
            placement->first_ship.none_variable=row;
        } else {
            placement->first_ship.variable_location_1 =row-1;
            placement->first_ship.variable_location_2 = row ;
            placement->first_ship.variable_location_3 = row + 1;
            placement->first_ship.none_variable=col;
        }
    } else if (type == SHIP_2) {
        if (placement->second_ship.orientation == HORIZONTAL) {
            placement->second_ship.variable_location_1 = col-1;
            placement->second_ship.variable_location_2 = col ;
            placement->second_ship.none_variable = row;
        } else {
            placement->second_ship.variable_location_1 = row-1;
            placement->second_ship.variable_location_2 = row ;
            placement->second_ship.none_variable = col;
        }
    }
}
// draw ships we selected
void draw_block(const Ship_Placement *placement) {
    if (placement->first_ship.none_variable != EMPTY_F) {
        if (placement->first_ship.orientation == HORIZONTAL) {
            for (int i = 0; i < SHIP_1_SIZE; i++) {
                tinygl_point_t point = {placement->first_ship.variable_location_1 + i, placement->first_ship.none_variable};
                tinygl_draw_point(point, 1);
            }
        } else if (placement->first_ship.orientation == VERTICAL) {
            for (int i = 0; i < SHIP_1_SIZE; i++) {
                tinygl_point_t point = {placement->first_ship.none_variable, placement->first_ship.variable_location_1 + i};
                tinygl_draw_point(point, 1);
            }
        }
    }
    if (placement->second_ship.none_variable != EMPTY_F) {
        if (placement->second_ship.orientation == HORIZONTAL) {
            for (int i = 0; i < SHIP_2_SIZE; i++) {
                tinygl_point_t point = {placement->second_ship.variable_location_1 + i, placement->second_ship.none_variable};
                tinygl_draw_point(point, 1);
            }
        } else if (placement->second_ship.orientation == VERTICAL) {
            for (int i = 0; i < SHIP_2_SIZE; i++) {
                tinygl_point_t point = {placement->second_ship.none_variable, placement->second_ship.variable_location_1 + i};
                tinygl_draw_point(point, 1);
            }
        }
    }
}

// move block position use color
void update_block(uint8_t size, Orientation orientation) {
    if (orientation == HORIZONTAL) {
        for (int col_offset = -1; col_offset < size-1; col_offset++) {
            int col_n = col + col_offset;
            if (col_n >= 0 && col_n < WIDTH) {
                tinygl_point_t point = {col_n, row};
                tinygl_draw_point(point, 1);
            }
        }
    } else if (orientation == VERTICAL) {
        for (int row_offset = -1; row_offset < size-1; row_offset++) {
            int row_n = row + row_offset;
            if (row_n >= 0 && row_n < HEIGHT) {
                tinygl_point_t point = {col, row_n};
                tinygl_draw_point(point, 1);
            }
        }
    } else {
        tinygl_point_t point = {col, row};
        tinygl_draw_point(point, 1);
    }
}

void tingle_orientation(Orientation *orientation_p) {
    if (*orientation_p == HORIZONTAL) {
        *orientation_p = VERTICAL;
    } else {
        *orientation_p = HORIZONTAL;
    }
}

bool placement_of_ship_one(Ship_Placement *placement) {
    uint8_t size = SHIP_1_SIZE;
    Orientation orientation_p = placement->first_ship.orientation;
    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            save_structure_location(placement, SHIP_1, row, col);  
                draw_block(placement);
                exit_loop = true;
                return true;
        }
        if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
            if ((orientation_p == HORIZONTAL && row < HEIGHT - 1) || 
                (orientation_p == VERTICAL && row <= HEIGHT - size)) {
                row++;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_EAST)) {
            if ((orientation_p == HORIZONTAL && col <= WIDTH -size ) || 
                (orientation_p == VERTICAL && col < WIDTH - 1 )) {
                    col++;
                }
        }
        if (navswitch_push_event_p(NAVSWITCH_WEST)) {
            if ((orientation_p == HORIZONTAL && col > 1 )|| (orientation_p == VERTICAL && col > 0)){
                col--;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
            if ((orientation_p == HORIZONTAL && row > 0) || (orientation_p == VERTICAL && row > 1)) {
                row--;
            }
        }

        button_update ();
        if (button_push_event_p(BUTTON1)) { 
            tingle_orientation(&orientation_p);
            if  (orientation_p == HORIZONTAL){
                 if (col == WIDTH - 1) {
                    col-=1;
                } else if (col==0) {
                    col+=1;
                } 
 
            } else if  (orientation_p == VERTICAL){
                if ( row == HEIGHT -1 )
                    row -= 1; }
                if (row==0) {
                    row+=1;
                }
                placement->first_ship.orientation = orientation_p; 
            } 
        tinygl_clear();
        draw_block(placement);
        update_block(size, orientation_p); 
    }
    return false;
}

bool placement_of_ship_two(Ship_Placement *placement) {
    Orientation orientation_p = placement->second_ship.orientation;
    uint8_t size= SHIP_2_SIZE;
    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            save_structure_location(placement, SHIP_2, row, col);  
            draw_block(placement);
            exit_loop = true;
            return true;
        }
        if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
            if(orientation_p == VERTICAL && row == 4) {
                row++;
            }
            if ((orientation_p == HORIZONTAL && row < HEIGHT - 1) || 
                (orientation_p == VERTICAL && row <= (HEIGHT - size))) {
                row++;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_EAST)) {
            if ((orientation_p== HORIZONTAL && col <= WIDTH - size) || 
                (orientation_p == VERTICAL && col < WIDTH-1 )) {
                    col++;
                }
        }
        if (navswitch_push_event_p(NAVSWITCH_WEST)) {
            if ((orientation_p == HORIZONTAL && col > 1) || 
                (orientation_p == VERTICAL && col > 0) ){
                col--;
            }
        }
        if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
            if ((orientation_p == HORIZONTAL && row>0)|| (orientation_p == VERTICAL && row > 1)) {
                row--;
            }
        }
        button_update ();
        if (button_push_event_p (BUTTON1)){ 

            tingle_orientation(&orientation_p);
            if  (orientation_p == HORIZONTAL){
                if(col ==0) {
                    col+=1;
                }
            } else if  (orientation_p == VERTICAL){
                    if ( row ==0 ) {
                        row += 1;
                    } 
                } 
                placement->second_ship.orientation = orientation_p; 
            } 
        tinygl_clear();
        draw_block(placement);
        update_block(size, orientation_p); 

    }
    return false;
}

bool placement_of_ship(Ship_Placement *placement, Shooting *shot, Object object_p, bool shooting[HEIGHT][WIDTH]) {
    Orientation orientation_p;
    uint8_t size;
    if (object_p==SHIP_1) {
        row = 0;
        col = 1;
        bool placed = placement_of_ship_one(placement);
        return placed;
    } else if (object_p == SHIP_2) {
        row = 1;
        col = 0;
        bool placed = placement_of_ship_two(placement);
        return placed;
    }

}


void initialise_ship_placement(Ship_Placement *placement) {
    placement->first_ship.variable_location_1 = EMPTY_F;
    placement->first_ship.variable_location_2 = EMPTY_F;
    placement->first_ship.variable_location_3 = EMPTY_F;
    placement->first_ship.none_variable = EMPTY_F;
    placement->first_ship.type = SHIP_1;
    placement->first_ship.orientation = HORIZONTAL;

    placement->second_ship.variable_location_1 = EMPTY_F;
    placement->second_ship.variable_location_2 = EMPTY_F;
    placement->second_ship.none_variable = EMPTY_F;
    placement->second_ship.type = SHIP_2;
    placement->second_ship.orientation = VERTICAL;
}

void initialise_shot(Shooting *shot) {
    shot->col = EMPTY_F;
    shot->row = EMPTY_F;
    shot->orientation = NONE;
    shot->type = SHOT;
}

