/** @file    missle_placement.h
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Manages the placement and tracking of shots fired in the game.
*/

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
 * Manages the placement of a shot using the navigation switch. The shot can be moved 
 * around the matrix, and once the switch is pressed, the shot location is checked. 
 * If it has not already been used, it is saved, and the shot's position is stored.
 * 
 * @param shot      Pointer to the Shooting structure holding the shot's row and column.
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 */
void save_shot_location( bool shooting[HEIGHT][WIDTH]);
/** 
 * Initializes the placement of shot by setting the static col and row variables 
 * to their starting positions. the navegation swritch is used to move shoot around and once push it will check whethere is has been placed before is not we will palce it.
 * @param shot       strusture tah thold th ecoloum adn row of the point we want to shoot
 *@param shooting    2D list that holds whether a shot has been firedin that location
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

#endif