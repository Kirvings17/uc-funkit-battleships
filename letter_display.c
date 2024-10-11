#include "letterdisplay.h"


void displaytext(char* text) {
    tinygl_text(text);
    uint16_t loop_count = 0;
    uint16_t loop_time = strlen(text) * (PACER_RATE*DELAY_VALUE);
    
    while (loop_count < loop_time) {
        pacer_wait();
        tinygl_update();
        navswitch_update();
        loop_count++;
    }
    tinygl_clear();
    tinygl_update();
}

void display_character(char character) {
    char buffer[2];
    buffer[0] = character;
    buffer[1] = '\0';
    displaytext(buffer);
}