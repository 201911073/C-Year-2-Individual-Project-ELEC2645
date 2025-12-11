#include <stdio.h> 
#include <string.h> 
#include <time.h> 

#include "log.h"

#define LOG_FILE_NAME "menu_log.csv" 

void log_menu_selection(int menu_choice, const char *tool_name, const char *status) 
{ 
   menu_log_entry entry; 

   entry.timestamp = time(NULL); 
   entry.menu_choice = menu_choice; 
   entry.tool_name = tool_name ? tool_name : "Unknown"; 
   entry.status = status ? status : "OK"; 

   FILE *fp = fopen(LOG_FILE_NAME, "a");

   if (fp == NULL) { 
      perror("Error opening file");
      return; 
   }

   char time_buffer[100];
   struct tm *local = localtime(&entry.timestamp);

   if (local != NULL) { 
      strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", local);
   } else { 
      strncpy(time_buffer, "unknown_time", sizeof(time_buffer));
      time_buffer[sizeof(time_buffer) - 1] = '\0'; 
   }

   fprintf(fp, "%s, %d, %s %s\n", time_buffer, entry.menu_choice, entry.tool_name, entry.status);

   fclose(fp);
}