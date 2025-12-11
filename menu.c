#include <stdio.h> 
#include "menu.h"

void print_menu(void)
{ 
   // MENU UI DESIGN (Custom Made)

   // Title
   printf("\n\t\tMINI SOUND DESIGN TOOLKIT\n");
   printf("\t\t-------------------------\n\n");

   // Main Menu Container
   printf("*********************************************************\n");
   printf("*                                                       *\n");
   printf("*  1. Waveform Generator              |\\                *\n");
   printf("*  2. Filter Design                   | \\__             *\n");
   printf("*  3. Loudness Conversion             |  __)            *\n");
   printf("*  4. Note Detector                   | /               *\n");
   printf("*  5. Exit Program                    |/                *\n");
   printf("*                                                       *\n");
   printf("*********************************************************\n");

   // ASCII Art (Speaker) - Centered, Right-Side
   // Items centered in box by moving cursor to nearest tab stop
   // Menu items/components within their own printf function for readability
}

int get_menu_choice(void)
{ 
   int choice; 

   printf("\nPlease choose a menu item: ");
   while (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) { 
      int c; 

      while ((c = getchar()) != '\n' && c != EOF) {}

      printf("Invalid input, please enter an integer between 1 and 5: "); 
   }

   return choice; 
}

/* 
Brief technical comments on the code: 
The Menu UI is self-explanetory, it simply displays a text UI, with an ASCII symbol I've taken form 
the internet. 

The slightly more intimidating function is the second. It simply reads an input (choice) which HAS 
to be an integer. We check to ensure scanf() returns 1, if it doesn't then it's because it's reading 
something that is NOT an integer. We ensure the choice is NOT below 1 or above 5. 

Lastly, if there IS an invalid input, we clear the buffer. Scanf() is pretty dangerous because it 
doesn't handle invalid inputs too well. So we manually clear the input stream/buffer using getchar(). 
This will go character by character through the buffer until we reach the EOF or new-line. Then we 
display an error message, and repeat the prompt. 

Useful coding blog post: 

https://zakuarbor.github.io/blog/a-look-at-input-buffer-using-scanf/
https://intro2c.sdds.ca/D-Modularity/input-functions
*/