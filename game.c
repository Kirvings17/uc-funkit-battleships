#include "system.h"
#include "pacer.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "navswitch.h"
#include "button.h"
#include <avr/io.h>
#include <stdint.h>
static uint8_t current_tunr =1;
static bool action_ preform=0; 



int main (void)
{
    system_init();
    
    while(1)
    {
        pacer_wait(); 
        if (current_tunr == player_1) {
            if  {
                #add actions
                action_preform=1;
            }
            if (action_preform==1) {
                current_tunr=1;
                action_preform=0;

            }
        } else if (current_tunr == player_1) {
            if  {
                #add action2
                action_preform=1;
            }
            if (action_preform==1) {
                current_tunr=1;
                action_preform=0;
            }
        }

       
    }
    return 0;
}
