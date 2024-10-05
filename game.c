#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include <avr/io.h>
#include <stdint.h>

#define PACER_RATE 500
#define MESSAGE_RATE 10
#define WIDTH 5
#define HEIGHT 7

// Block position
static uint8_t row = 0;
static uint8_t col = 1;
static bool text_display = 0;
static bool horizontal = 1;

// Function to update block display
static void update_block(void)
{
    // Clear the previous points
    tinygl_clear();

    if (horizontal) {
        // Draw a horizontal block
        for (int col_offset = -1; col_offset <= 1; col_offset++) {
            int col_n = col + col_offset;
            if (col_n >= 0 && col_n < WIDTH) {
                tinygl_point_t point = {col_n, row};
                tinygl_draw_point(point, 1);
            }
        }
    } else {
        // Draw a vertical block
        for (int row_offset = -1; row_offset <= 1; row_offset++) {
            int row_n = row + row_offset;
            if (row_n >= 0 && row_n < HEIGHT) {
                tinygl_point_t point = {col, row_n};
                tinygl_draw_point(point, 1);
            }
        }
    }
}

int main(void)
{
    system_init();
    navswitch_init();
    tinygl_init(PACER_RATE);
    tinygl_font_set(&font5x7_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text("WELCOME TO BATTLE SHIP");

    pacer_init(PACER_RATE);

    // Set Pin D7 as input for toggling block orientation
    DDRD &= ~(1 << 7);

    while (1) {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        if (text_display == 0) {
            // Show welcome message until NAVSWITCH_PUSH is pressed
            if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
                tinygl_clear();
                text_display = 1;
            }
        } else {
            // Control movement when the text is no longer displayed
            if (navswitch_push_event_p(NAVSWITCH_NORTH) && row > 0) {
                row--;
            }
            if (navswitch_push_event_p(NAVSWITCH_SOUTH) && row < (HEIGHT - 1)) {
                row++;
            }
            if (navswitch_push_event_p(NAVSWITCH_EAST) && col < (WIDTH - 1)) {
                col++;
            }
            if (navswitch_push_event_p(NAVSWITCH_WEST) && col > 0) {
                col--;
            }

            // Toggle between horizontal and vertical orientation using Pin D7
            if (PIND & (1 << 7)) {
                horizontal = !horizontal;
            }

            // Update block position
            update_block();
        }
    }

    return 0;
}
