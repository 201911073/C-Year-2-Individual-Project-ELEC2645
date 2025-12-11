#ifndef LOG_H
#define LOG_H

#include <time.h> 

typedef struct { 
   time_t timestamp; 
   int menu_choice; 
   const char *tool_name; 
   const char *status; 
}  menu_log_entry; 

void log_menu_selection(int menu_choice, const char *tool_name, const char *status);

#endif // LOG_H
