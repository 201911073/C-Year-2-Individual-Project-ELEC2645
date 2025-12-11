/* 
* Program Name: Year 2 Individual C-Programming Project
* 
* Author: Alejandro Mychalkiw Castillo
* 
* Purpose: This is a Mini Sound Design Toolkit designed for audio engineers, and engineers
* alike. It has a variety of tools that are useful across various fields of engineering. I hope 
* you enjoy it as much as I did programming it. 
* 
* Last Modified Date: 09/12/2025 
*/



#include <stdio.h> 
#include <string.h>
#include <math.h> 
#include <stdbool.h> 

#include "menu.h"
#include "loudness.h"
#include "waveform.h"
#include "filter.h"
#include "pitch.h"
#include "ui.h"
#include "log.h"

int main(void)
{
   bool running = true; 

   while (running) { 
      print_menu();
      int choice = get_menu_choice();

      switch(choice) { 
         case 1: 
         log_menu_selection(1, "Waveform Generator", "SELECTED");
         show_loading_bar("Waveform Generator");
            generate_waveform();
            break; 
         case 2: 
            log_menu_selection(2, "Filter Designer", "SELECTED");
            show_loading_bar("Filter Designer");
            design_filter();
            break; 
         case 3: 
            log_menu_selection(3, "Loudness Converter", "SELECTED");
            show_loading_bar("Loudness Converter");
            convert_loudness();
            break; 
         case 4: 
            log_menu_selection(4, "Pitch Detector", "SELECTED");
            show_loading_bar("Pitch Detector");
            detect_pitch();
            break; 
         case 5: 
            printf("Exiting the Mini Sound Design Toolkit...\n");
            running = false; 
            break; 
      }
   }

   return 0; 
}

// Compile terminal command: gcc-14 main.c waveform.c input.c ui.c log.c pitch.c filter.c loudness.c menu.c -o main