/** @file    place_ship.h
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Determines and saves the position of 2 ships
*/

#ifndef PLACE_SHIP_H
#define PLACE_SHIP_H


#include <stdint.h>
#include <stdbool.h>
#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include <avr/io.h>
#include "button.h"



#define WIDTH 5
#define HEIGHT 7
#define EMPTY_F 16 
#define SHIP_1_SIZE 3
#define SHIP_2_SIZE 2
#define SHOT_SIZE 1

typedef enum { SHOT,
    SHIP_2,
    SHIP_1 
    } Object;
typedef enum {
    HORIZONTAL,
    VERTICAL,
    NONE
    } Orientation;

typedef struct {
    Object type;
    uint8_t row;
    uint8_t col;
    Orientation orientation ;

} Shooting;

typedef struct {
    uint8_t variable_location_1; //CHANGE ALL INSTANCES OF "variable_location", "none_variable" TO A MORE APPROPRIATE NAME
    uint8_t variable_location_2;
    uint8_t variable_location_3;
    uint8_t none_variable;
    Object type;
    Orientation orientation;
} First_Ship;

typedef struct {
    uint8_t variable_location_1;
    uint8_t variable_location_2;
    uint8_t none_variable;
    Object type;
    Orientation orientation;
    
} Second_Ship;

typedef struct {
    First_Ship first_ship;
    Second_Ship second_ship;
  
} Ship_Placement;
// bool is_point_been_placed(uint8_t row_shoot, uint8_t col_shoot, bool shotting[HEIGHT][WIDTH]);
// void save_location_shoot(uint8_t row, uint8_t col, bool shotting[HEIGHT][WIDTH]) ;
// void draw_all_points(bool shotting[HEIGHT][WIDTH]) ;
// void update_point(void);


uint8_t is_button_pressed(void);
void save_structure_location(Ship_Placement *placement, Object type, uint8_t row, uint8_t col);
void draw_block(const Ship_Placement *placement);
void update_block(uint8_t size, Orientation orientation);
bool placement_of_ship( Ship_Placement *placement, Shooting *shot, Object object_p, bool shooting[HEIGHT][WIDTH]);
void initialise_ship_placement(Ship_Placement *placement) ;
void initialise_shot(Shooting *shot);
bool placement_of_ship_one(Ship_Placement *placement);
bool placement_of_ship_two(Ship_Placement *placement);
// void placement_shot(Shootting *shoot,bool shotting[HEIGHT][WIDTH]);
void tingle_orientation(Orientation *orientation_p);


#endif 
