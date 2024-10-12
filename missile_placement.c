/** @file    missle_placement.c
    @authors Katherine Irving Seguel, Tara Stevens
    @date    14 October 2024
    @brief   Manages the placement and tracking of shots fired in the game.
*/

#include "missile_placement.h"
#include "place_ship.h"
/** 
 * Holds the current row position of the shot. 
 */
static uint8_t row = 0;
/** 
 * Holds the current column position of the shot. 
 */
static uint8_t col =0;

/** 
 * Displays all previously fired shots on the LED matrix.
 * 
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 */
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
/** 
 * Checks whether the current shot location has already been used.
 * 
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 * @return true if the shot has already been fired, false otherwise.
 */
bool has_point_been_placed( bool shooting[HEIGHT][WIDTH]) {
    return shooting[row][col];
}
/** 
 * Manages the placement of a shot using the navigation switch. The shot can be moved 
 * around the matrix, and once the switch is pressed, the shot location is checked. 
 * If it has not already been used, it is saved, and the shot's position is stored.
 * 
 * @param shot      Pointer to the Shooting structure holding the shot's row and column.
 * @param shooting  2D array that tracks whether a shot has been fired at each location.
 */
void save_shot_location( bool shooting[HEIGHT][WIDTH]) {
    shooting[row][col] = true; 
}

/** 
 * Initializes the placement of shot by setting the static col and row variables 
 * to their starting positions. the navegation swritch is used to move shoot around and once push it will check whethere is has been placed before is not we will palce it.
 * @param shot       strusture tah thold th ecoloum adn row of the point we want to shoot
 *@param shooting    2D list that holds whether a shot has been firedin that location
 */
void shot_placement(Shooting *shot, bool shooting[HEIGHT][WIDTH]) {
    col = 0;
    row = 0;
    bool exit_loop = false;

    while (!exit_loop) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            if (!has_point_been_placed(shooting)) {
                save_shot_location(shooting);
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

/** 
 * Draws the current shot on the LED matrix at the current row and column.
 */
void update_shot(void) {
        tinygl_point_t point = {col, row};
        tinygl_draw_point(point, 1);
}
/** 
 * Initializes the Shooting structure to default values.
 * 
 * @param shot  Pointer to the Shooting structure to initialize.
 */

void initialise_shot(Shooting *shot) {
    shot->col = EMPTY_F;
    shot->row = EMPTY_F;
}
