/** @file    shot_placement.h
    @authors Katherine Irving Seguel, Tara Stevens
    @date    5 October 2024
    @brief   Manages the placement and tracking of shots fired in the game.
*/

#ifndef SHOT_PLACEMENT_H
#define SHOT_PLACEMENT_H

#include <stdint.h>
#include <stdbool.h>
#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include <avr/io.h>
#include "place_ship.h"


/** 
 * Structure that stores the data for a shot being placed.
 */
typedef struct {
    uint8_t row; /**<row location of Shooting*/
    uint8_t col;/**<col location of Shooting*/
} Shooting;

/** 
 * Displays all previously fired shots on the LED matrix.
 * 
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 */
void draw_all_points(bool shooting[HEIGHT][WIDTH]);

/** 
 * Checks whether the current shot location has already been used.
 * 
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 * @return true if the shot has already been fired, false otherwise.
 */
bool has_point_been_placed( bool shooting[HEIGHT][WIDTH]);

/** 
 * Saves the current shot location by marking it as fired in the shooting array.
 * 
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 */
void save_shot_location( bool shooting[HEIGHT][WIDTH]);
/** 
 * Manages the placement of a shot using the navigation switch. The shot can be moved 
 * around the matrix, and once the switch is pressed, the shot location is checked. 
 * If it has not already been used, it is saved, and the shot's position is stored.
 * 
 * @param shot      Pointer to the Shooting structure holding the shot's row and column.
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 */
void shot_placement(Shooting *shot, bool shooting[HEIGHT][WIDTH]) ;
/** 
 * Draws the current shot on the LED matrix at the current row and column.
 */
void update_shot(void);
/** 
 * Initializes the Shooting structure to default values.
 * 
 * @param shot  Pointer to the Shooting structure to initialize.
 */

void initialise_shot(Shooting *shot);

#endif /* SHOT_PLACEMENT_H */