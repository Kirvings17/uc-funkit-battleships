#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "button.h"

#define PACER_RATE 500
#define MESSAGE_RATE 10
static uint8_t player = 0;


void display_character (char character)
{
   char buffer[2];
   buffer[0] = character;
   buffer[1] = '\0';
   tinygl_text (buffer);
}

int main (void)
{
   char character = '#';

   system_init ();
   tinygl_init (PACER_RATE);
   tinygl_font_set (&font5x7_1);
   tinygl_text_speed_set (MESSAGE_RATE);
   navswitch_init ();
   ir_uart_init ();
   button_init ();

   pacer_init (PACER_RATE);

   display_character(character);  // Initial character display

   while (1)
   {
       pacer_wait ();
       tinygl_update ();
       navswitch_update ();


       // Player 1 is the person that pushes in navswitch at the beginning
       if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            player = 1;
       }

       // Player 2 is the person that pushes the button at the beginning
       if (button_push_event_p (0)) {
            player = 2;
       }

       // Confirm what player you are once both players have been selected
       
       if (player == 1)
       {
            display_character("1");

       } else if (player == 2)
       {
            display_character("2");
       }
       

   }

   return 0;
}