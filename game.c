#include "placeship.h"

int main(void) {
    system_init();
    navswitch_init();
    tinygl_init(PACER_RATE);
    tinygl_text_speed_set(MESSAGE_RATE);

    Ship_Placement placement;
    initialize_ship_placement(&placement);

    pacer_init(PACER_RATE);
    
    if (placement_of_ship(1, 3, &placement)){
    placement_of_ship(0, 2, &placement);
    }

    tinygl_clear();
    draw_block(&placement);

    while (1) {
        pacer_wait();
        tinygl_update();
    }

    return 0;
}


