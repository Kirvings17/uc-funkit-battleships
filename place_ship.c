/** @file    place_ship.c
 * @authors Katherine Irving Seguel, Tara Stevens
 * @date    14 October 2024
 * @brief   Manages ship placement and orientation on the LED matrix. 
 * 
 * This module provides functions to move, place, and store the positions of two ships 
 * on the matrix using the navigation switch. The first ship has a size of 3, and the 
 * second ship has a size of 2. Ships can be positioned horizontally or vertically, 
 * and their orientation can be toggled using the PD7 button. 
 */
#include "place_ship.h"

/** 
 * Holds the current row position of the ship. 
 * For SHIP_1, this is the middle position. For SHIP_2, this is the rightmost light's position.
 */
static uint8_t row = 0;

/** 
 * Holds the current column position of the ship. 
 * For SHIP_1, this is the middle position. For SHIP_2, this is the rightmost light's position.
 */
static uint8_t col = 0;


/** 
 * Saves the current row and column positions into the given Ship_placement structure.
 * 
 * @param placement  Pointer to the Ship_Placement structure to store ship data.
 * @param type       Enum value representing the type of ship being placed.
 */
void save_structure_location(Ship_Placement *placement, Object type) {
    if (type == SHIP_1) {
        if (placement->first_ship.orientation == HORIZONTAL) {
            placement->first_ship.variable_location_1 = col-1;
            placement->first_ship.variable_location_2 = col;
            placement->first_ship.variable_location_3 = col + 1;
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


/** 
 * Draws the placed ships on the matrix based on their stored locations.
 * 
 * @param placement  Pointer to the Ship_Placement structure containing ship data.
 */

void draw_block(const Ship_Placement *placement) {
    if (placement->first_ship.none_variable != EMPTY_F) { //Draw if SHIP_1 has been places
        if (placement->first_ship.orientation == HORIZONTAL) {//If orientation is HORIZONTAL 
            for (int i = 0; i < SHIP_1_SIZE; i++) {
                tinygl_point_t point = {placement->first_ship.variable_location_1 + i, placement->first_ship.none_variable};
                tinygl_draw_point(point, 1);
            }
        } else if (placement->first_ship.orientation == VERTICAL) {//If orientation is VERTICAL 
            for (int i = 0; i < SHIP_1_SIZE; i++) {
                tinygl_point_t point = {placement->first_ship.none_variable, placement->first_ship.variable_location_1 + i};
                tinygl_draw_point(point, 1);
            }
        }
    }
    if (placement->second_ship.none_variable != EMPTY_F) {//Draw if SHIP_2 has been places
        if (placement->second_ship.orientation == HORIZONTAL) {//If orientation is HORIZONTAL
            for (int i = 0; i < SHIP_2_SIZE; i++) {
                tinygl_point_t point = {placement->second_ship.variable_location_1 + i, placement->second_ship.none_variable};
                tinygl_draw_point(point, 1);
            }
        } else if (placement->second_ship.orientation == VERTICAL) {//If orientation is VERTICAL 
            for (int i = 0; i < SHIP_2_SIZE; i++) {
                tinygl_point_t point = {placement->second_ship.none_variable, placement->second_ship.variable_location_1 + i};
                tinygl_draw_point(point, 1);
            }
        }
    }
}

/** 
 * Updates the current ship position on the matrix based on its size and orientation.
 * @param size         The size of the ship.
 * @param orientation  The orientation of the ship (HORIZONTAL or VERTICAL).
 */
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
/** 
 * Toggles the ship orientation between HORIZONTAL and VERTICAL.
 * 
 * @param orientation_p  Pointer to the orientation variable to modify.
 */ 
void tingle_orientation(Orientation *orientation_p) {
    if (*orientation_p == HORIZONTAL) {
        *orientation_p = VERTICAL;
    } else {
        *orientation_p = HORIZONTAL;
    }
}




/** 
 * This function uses the navigation switch to move and place SHIP_1 on the matrix. 
 * Once the switch is pressed, it saves the ship's location. If the button (PD7) is pressed, 
 * the orientation of the ship will change between horizontal and vertical.
 * 
 * @param placement  Address of the Ship_Placement structure where the ship's location will be stored.
 */


void placement_of_ship_one(Ship_Placement *placement) {
    uint8_t size = SHIP_1_SIZE;
    Orientation orientation_p = placement->first_ship.orientation;
    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            save_structure_location(placement, SHIP_1);  
                draw_block(placement);
                exit_loop = true;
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
        if (button_push_event_p(BUTTON1)) { //If button gets psuh we cahnge orientation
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
}

/** 
 * This function uses the navigation switch to move and place SHIP_2 on the matrix. 
 * Once the switch is pressed, it saves the ship's location. If the button (PD7) is pressed, 
 * the orientation of the ship will toggle between vertical and horizontal.
 * 
 * @param placement  Address of the Ship_Placement structure where the ship's location will be stored.
 */


void placement_of_ship_two(Ship_Placement *placement) {
    Orientation orientation_p = placement->second_ship.orientation;
    uint8_t size= SHIP_2_SIZE;
    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            save_structure_location(placement, SHIP_2);  
            draw_block(placement);
            exit_loop = true;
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
        if (button_push_event_p (BUTTON1)){  //If button gets psuh we cahnge orientation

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
}


/** 
 * Initializes the placement of ships by setting the static col and row variables 
 * to their starting positions. It then calls either placement_of_ship_one or 
 * placement_of_ship_two based on the type of ship being placed.
 * 
 * @param placement  Address of the Ship_Placement structure to store the ship's position.
 * @param type       Enum value representing the type of ship to position (SHIP_1 or SHIP_2).
 */

void placement_of_ship(Ship_Placement *placement, Object object_p) {
    if (object_p==SHIP_1) {
        row = 0;
        col = 1;
        placement_of_ship_one(placement);
    } else if (object_p == SHIP_2) {
        row = 1;
        col = 0;
        placement_of_ship_two(placement);
    }

}
/** 
 * Initializes the Ship_Placement structure to default values.
 * @param placement  Pointer to the `Ship_Placement` structure to initialize.
 */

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

