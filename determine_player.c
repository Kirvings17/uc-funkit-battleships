#include "determine_player.h"
#include "timer.h"

// #define PACER_RATE 500
// #define MESSAGE_RATE 10



void display_character (char character)
{
   char buffer[2];
   buffer[0] = character;
   buffer[1] = '\0';
   tinygl_text (buffer);
}

bool player_determine (void)
{
     //char* message = "WELCOME TO BATTLESHIP";

     //    system_init ();
     //    tinygl_init (PACER_RATE);
     //    tinygl_font_set (&font5x7_1);
     //    tinygl_text_speed_set (MESSAGE_RATE);

     //    button_init ();

     //    pacer_init (PACER_RATE);

     //displaytext(message);  // Initial message display

     bool player_number = 1;
     bool player_selected = 0;
     bool opponent_selected = 0;
     bool stop = 0; //stops silly things from happening once both players have been selected
     bool stop_loop = 0; //stop loop once players selected

     while (!stop_loop)
     {       
          pacer_wait ();
          tinygl_update ();
          navswitch_update ();


          // Player 1 is the person that pushes in navswitch at the beginning
          if (navswitch_push_event_p(NAVSWITCH_PUSH) && !player_selected && !stop) {
               player_selected = 1;
               player_number = 1;
          }


          //send signal to other player that you have selected player 1, making other player 2
          if (player_selected && !stop)
          {
               ir_uart_putc ('a');
               opponent_selected = 1;
          }

          // Checks if opponent has choosen what player they are
          if (ir_uart_read_ready_p () && !stop)
          {
               char ch;
               ch = ir_uart_getc ();
               if (ch == 'a')
               {
                    opponent_selected = 1;
                    player_selected = 1;
                    player_number = 0;
                    ir_uart_putc ('b');
               } else if (ch == 'b')
               {
                    opponent_selected = 1;
               }
          }


          //continue into game if player 1 & 2 have been selected
          if (player_selected && opponent_selected)
          {
               stop_loop = 1;
          }

     }
     return player_number;
}