#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include "button.h"
#include <avr/io.h>
#include <stdint.h>


#define PACER_RATE 500
#define MESSAGE_RATE 21
#define WIDTH 5
#define HEIGHT 7

// location where point should start
static uint8_t row =0;
static uint8_t col =1;
static bool text_display = 0;
static bool horizontal = 1;

static void update_block(void)
{
    if (text_display == 1) {
         tinygl_clear();
    }
    if (horizontal) { 
        // Draw a horizontal block centered at (col, row)
        for (int col_offset = -1; col_offset <= 1; col_offset++) {
            int col_n = col + col_offset;
            if (col_n >= 0 && col_n < WIDTH) {
                tinygl_point_t point = {col_n, row};
                tinygl_draw_point(point, 1); // Turn on LED
            }
        }
    } else {
        // Draw a vertical block centered at (col, row)
        for (int row_offset = -1; row_offset <= 1; row_offset++) {
            int row_n = row + row_offset;
            if (row_n >= 0 && row_n < HEIGHT) {
                tinygl_point_t point = {col, row_n};
                tinygl_draw_point(point, 1); // Turn on LED
            }
        }
    }
}

int main (void)
{
    system_init();
    navswitch_init();
    tinygl_init (PACER_RATE);
    tinygl_font_set (&font5x7_1);
    tinygl_text_speed_set (MESSAGE_RATE); 
    tinygl_text_mode_set (TINYGL_TEXT_MODE_SCROLL);
    tinygl_text("WELCOME TO BATTLE SHIP");
    pacer_init (PACER_RATE);
    DDRD &= ~(1 << 7);
    while(1)
    {
        pacer_wait();
        tinygl_update();
        navswitch_update();
// w=5
        if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
            if (horizontal && row > 0) {
                row--; 
            } else if (!horizontal && row > 1) {
                row--; 
            } 
        } 

        // Move Down (South)
        if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
            if (horizontal && row < (HEIGHT - 1)) {
                row++; 
            } else if (!horizontal && row < (5)) {
                row++; 
            } 
        }

        // Move Right (East)
        if (navswitch_push_event_p(NAVSWITCH_EAST)) {
            if (horizontal && col < (WIDTH - 2)) { // Allow full width
                col++; 
            } else if (!horizontal && col < (WIDTH-1)) {
                col++; 
            } 
        }

        // Move Left (West)
        if (navswitch_push_event_p(NAVSWITCH_WEST)) {
            if (horizontal && col > 1) {
                col--; 
            } else if (!horizontal && col >0) {
                col--; 
            } 
        }
        if(navswitch_push_event_p (NAVSWITCH_PUSH)) {
            if (text_display == 0) {
            tinygl_clear();
            text_display =1;
            }
        }
        if (text_display ==1) {
            update_block();
            tinygl_update();
        } 
        if (PIND & (1 << 7)) {
            horizontal = !horizontal;
        }
    }
    return 0;
}
