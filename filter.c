#include <stdio.h> 
#include <math.h> 

#include "filter.h"

// Read a positive value with basic validation
double read_value(char *prompt)
{ 
   double x; 
   int result; 

   while (1) { 
      printf("%s", prompt); 
      result = scanf("%lf", &x); 

      // Handle non-numeric input + clear buffer
      if (result != 1) { 
         int c; 
         printf("Invalid input. Please enter a number. \n"); 

         while ((c = getchar()) != '\n' && c != EOF) {}
      }

      // Enforce positive values
      if (x <= 0.0) { 
         printf("The value entered must be positive.\n"); 
      }

      return x; 
   }
}

// Read an integer within given range
int read_int_in_range(char *prompt, int min, int max) 
{ 
   int value, result; 

   while (1) { 
      printf("%s", prompt); 
      result = scanf("%d", &value); 

      if (result != 1) { 
         int c; 
         printf("Input must be an integer.\n"); 
         while ((c = getchar()) != '\n' && c != EOF) {}
      }

      // Range check for integers
      if (value < min || value > max) { 
         printf("Please enter a value between %d and %d.\n", min, max); 
      }

      return value; 
   }
}

// Print capacitance in human-friendly unit (mf, nF, ...)
void print_capacitance(double C)
{ 
   if (C >= 1e-3) 
      printf("C is approximately %.3f mF\n", C * 1e3); 
   else if (C >= 1e-6)
      printf("C is approximately %.3f µF\n", C * 1e6); 
   else if (C >= 1e-9)
      printf("C is approximately %.3f nF\n", C * 1e9); 
   else 
      printf("C is approximately %.3f F\n", C); 
}

// Print resistance in human-friendly unit (K, M, ...)
void print_resistance(double R)
{ 
   if (R >= 1e6) 
      printf("R is approximately %.3f MΩ\n", R * 1e-6); 
   else if (R >= 1e3)
      printf("R is approximately %.3f KΩ\n", R * 1e-3);  
   else 
      printf("R is approximately %.3f Ω\n", R); 
}

// Tie it all together: RC Filter Design helper

void design_filter(void)
{ 
   int menu_choice, solve_choice; 
   filter_type filter; 
   double fc, R, C; 

   printf("\n\tRC FILTER DESIGNER\n");
   printf("\t------------------\n\n");

   // Top-level menu to choose filter type
   printf("Select a filter type: \n");
   printf(" 1. RC Low-Pass Filter\n");
   printf(" 2. RC High-Pass Filter\n");
   printf(" 3. Return to main menu\n");  
   
   menu_choice = read_int_in_range("Enter a choice (1-3): ", 1, 3);

   switch (menu_choice) { 
      case 1: 
         filter = FILTER_LOW_PASS; 
         break; 
      case 2: 
         filter = FILTER_HIGH_PASS; 
         break; 
      case 3: 
         return; // User chose to exit
      default: 
         return;
   }

   // Get desired cutoff frequency
   fc = read_value("\nEnter a desired cutoff frequency (Hz): ");
   
   printf("\nChoose what to calculate...\n");
   printf("1. Calculate C given R and fc\n"); 
   printf("2. Calculate R given C and fc\n"); 

   solve_choice = read_int_in_range("Enter a choice (1-2): ", 1, 2);

   switch (solve_choice) { 
      case 1: 
         // Given R and fc, compute C using fc = 1 / (2 * pi * RC)
         R = read_value("\nEnter resistor (R) value: ");

         C = 1.0 / (2.0 * M_PI * R * fc); 

         printf("\nFilter designed. Given R = %.3f:\n", R); 
         print_capacitance(C);
         break;
      case 2: 
         C = read_value("\nEnter a capacitance (C) value: "); 

         R = 1.0 / (2.0 * M_PI * C * fc); 

         printf("\nFilter designed. Given C = %.3f: \n", C); 
         print_resistance(R); 
         break; 
   }

   printf("Use these components values in your circuit.\n"); 
   printf("Returning to main menu...\n");
}