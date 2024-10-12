/** @file    place_ship.h
 * @authors Katherine Irving Seguel, Tara Stevens
 * @date    14 October 2024
 * @brief   Manages ship placement and orientation on the LED matrix. 
 * 
 * This module provides functions to move, place, and store the positions of two ships 
 * on the matrix using the navigation switch. The first ship has a size of 3, and the 
 * second ship has a size of 2. Ships can be positioned horizontally or vertically, 
 * and their orientation can be toggled using the PD7 button. 
 */

#ifndef PLACE_SHIP_H
#define PLACE_SHIP_H


#include <stdint.h>
#include <stdbool.h>
#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "navswitch.h"
#include <avr/io.h>
#include "button.h"


/** Width of the matrix. */
#define WIDTH 5
/** Height of the matrix. */
#define HEIGHT 7
/** Definition of an empty value for uninitialized positions. */
#define EMPTY_F 16 
/** Size of the first ship (SHIP_1). */
#define SHIP_1_SIZE 3
/** Size of the second ship (SHIP_2). */
#define SHIP_2_SIZE 2

/** 
 * Enum that defines the type of an object, representing which ship is being placed 
 * (either SHIP_1 or SHIP_2). 
 */
typedef enum {
    SHIP_2,  /**< Second ship (size 2). */
    SHIP_1   /**< First ship (size 3). */
} Object;

/** 
 * Enum that defines the possible orientations a ship can have (horizontal or vertical). 
 */
typedef enum {
    HORIZONTAL, /**< Ship placed horizontally. */
    VERTICAL    /**< Ship placed vertically. */
} Orientation;

/** 
 * Structure to store the data for the first ship (SHIP_1). 
 */
typedef struct {
    uint8_t variable_location_1; /**< Location of the first segment. */
    uint8_t variable_location_2; /**< Location of the second segment. */
    uint8_t variable_location_3; /**< Location of the third segment. */
    uint8_t none_variable;       /**< Constant coordinate (row or column). */
    Object type;                 /**< Type of the ship (SHIP_1). */
    Orientation orientation;     /**< Orientation of the ship. */
} First_Ship;

/** 
 * Structure to store the data for the second ship (SHIP_2). 
 */
typedef struct {
    uint8_t variable_location_1; /**< Location of the first segment. */
    uint8_t variable_location_2; /**< Location of the second segment. */
    uint8_t none_variable;       /**< Constant coordinate (row or column). */
    Object type;                 /**< Type of the ship (SHIP_2). */
    Orientation orientation;     /**< Orientation of the ship. */
    
} Second_Ship;

/** 
 * Structure that holds both`First_Ship and Second_Ship. 
 */
typedef struct {
    First_Ship first_ship; /**< Data for the first ship. */
    Second_Ship second_ship; /**< Data for the second ship. */
} Ship_Placement;



/** 
 * Saves the current row and column positions into the given Ship_placement structure.
 * 
 * @param placement  Pointer to the Ship_Placement structure to store ship data.
 * @param type       Enum value representing the type of ship being placed.
 */
void save_structure_location(Ship_Placement *placement, Object type);
/** 
 * Draws the placed ships on the matrix based on their stored locations.
 * 
 * @param placement  Pointer to the Ship_Placement structure containing ship data.
 */

void draw_block(const Ship_Placement *placement);
/** 
 * Updates the current ship position on the matrix based on its size and orientation.
 * @param size         The size of the ship.
 * @param orientation  The orientation of the ship (HORIZONTAL or VERTICAL).
 */
void update_block(uint8_t size, Orientation orientation);
/** 
 * Initializes the Ship_Placement structure to default values.
 * @param placement  Pointer to the `Ship_Placement` structure to initialize.
 */
void initialise_ship_placement(Ship_Placement *placement) ;
/** 
 * This function uses the navigation switch to move and place SHIP_1 on the matrix. 
 * Once the switch is pressed, it saves the ship's location. If the button (PD7) is pressed, 
 * the orientation of the ship will change between horizontal and vertical.
 * 
 * @param placement  Address of the Ship_Placement structure where the ship's location will be stored.
 */
void placement_of_ship_one(Ship_Placement *placement);
/** 
 * This function uses the navigation switch to move and place SHIP_2 on the matrix. 
 * Once the switch is pressed, it saves the ship's location. If the button (PD7) is pressed, 
 * the orientation of the ship will toggle between vertical and horizontal.
 * 
 * @param placement  Address of the Ship_Placement structure where the ship's location will be stored.
 */
void placement_of_ship_two(Ship_Placement *placement);
/** 
 * Initializes the placement of ships by setting the static col and row variables 
 * to their starting positions. It then calls either placement_of_ship_one or 
 * placement_of_ship_two based on the type of ship being placed.
 * 
 * @param placement  Address of the Ship_Placement structure to store the ship's position.
 * @param type       Enum value representing the type of ship to position (SHIP_1 or SHIP_2).
 */
void placement_of_ship(Ship_Placement *placement, Object object_p);
/** 
 * Toggles the ship orientation between HORIZONTAL and VERTICAL.
 * 
 * @param orientation_p  Pointer to the orientation variable to modify.
 */ 
void tingle_orientation(Orientation *orientation_p);


#endif 
