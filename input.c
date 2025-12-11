#include "input.h"

int read_double_line(const char *prompt, double *out_value)
{
   char buffer[100]; 

   printf("%s", prompt); 
   if (!fgets(buffer, sizeof(buffer), stdin)) { 
      return 0; 
   } 

   char *space; 
   double value = strtod(buffer, &space);

   while(*space == ' ') { 
      space++; 
   }

   if (space == buffer || (*space != '\n' && *space != '\0')) { 
      printf("Invalid numeric input.\n"); 
      return 0; 
   }

   *out_value = value; 
   return 1; 
}