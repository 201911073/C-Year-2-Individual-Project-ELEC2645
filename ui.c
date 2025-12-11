#include <stdio.h> 
#include <time.h> 

// Discuss additional header files used 

#include "ui.h"

void show_loading_bar(const char *tool_name)
{ 
   const int bar_width = 20;
   const long delay_ms = 60; 
   
   printf("\nOpening %s...\n\n", tool_name);
   printf("Please wait: \n"); 

   for (int i = 0; i <= bar_width; ++i) { 

      int percent = (i * 100) / bar_width;

      printf("\r[");

      for (int j = 0; j < bar_width; ++j) { 
         
         if (j < i) { 
            printf("#");
         } else { 
            printf(" "); 
         }
      }
      
      printf("] %3d%%", percent);
      fflush(stdout); 

      struct timespec ts; 
      ts.tv_sec = 0; 
      ts.tv_nsec = delay_ms * 1000000L; 
      nanosleep(&ts, NULL);
   }

   printf("\n\n");
}

/* 
References: 
https://gist.github.com/amullins83/24b5ef48657c08c4005a8fab837b7499
https://github.com/oysteijo/progressbar/blob/main/example.c
https://stackoverflow.com/questions/20947161/how-to-make-a-progress-bar-using-printf


*/