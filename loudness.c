#include <stdio.h> 
#include <math.h>
#include <ctype.h> 

#include "loudness.h" 

// Accepts a double and rejects any trailing characters
int read_number(double *out)
{ 
   int status = scanf("%lf", out);

   if (status != 1) { 
      return 0; 
   }

   // Look ahead to ensure nothing but spaces + newline
   int c = getchar(); 
   while (c == ' ') { 
      c = getchar(); 
   }

   // Aceept input only if cleanly terminated
   if (c == '\n' || c == EOF) { 
      return 1; 
   }

   // Discard leftover junk
   while (c != '\n' && c != EOF) { 
      c = getchar();
   }

   return 0;
}

// Menu-driven loudness converter between ratios and dB
void convert_loudness(void) 
{ 
   int choice; 
   double input, result; 

   printf("\n\t\tLOUDNESS CONVERTER\n");
   printf("\t\t------------------\n\n");

   // Main Menu Container
   printf("*********************************************************\n");
   printf("*                                                       *\n");
   printf("*  Select Conversion Type                               *\n");
   printf("*  1. Power Ratio -> dB                                 *\n");
   printf("*  2. Ampltiude Ratio -> dB                             *\n");
   printf("*  3. dB -> Power Ratio                                 *\n");
   printf("*  4. dB -> Ampltiude Ratio                             *\n");
   printf("*  5. Exit Menu Item                                    *\n");
   printf("*                                                       *\n");
   printf("*********************************************************\n");

   printf("Enter choice (1-5): "); 
   if (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) { 
      printf("Invalid choice.\n"); 

      int c; 
      while ((c = getchar()) != '\n' && c != EOF) {}
      return; 
   }


   // Perform selected conversion using standard dB formulas
   switch (choice) {
      case 1: 
         // Power ratio -> dB: L = 10 * log10(P2/P1)
         printf("Enter a power ratio P2/P1: "); 
         if (!read_number(&input) || input <= 0.0) { 
            printf("That is an invalid power ratio. It must be > 0.\n"); 
            break; 
         }
         result = 10.0 * log10(input);
         printf("L = %.3f dB\n", result); 
         break; 
      case 2: 
         // Amplitude ratio -> dB: L = 20 log10(A2/A1)
         printf("Enter a ampltiude ratio A2/A1: "); 
         if (!read_number(&input) || input <= 0.0) { 
            printf("That is an invalid input ratio. Must be > 0.\n"); 
            break; 
         }
         result = 20 * log10(input); 
         printf("L = %.3f dB\n", result); 
         break;
      case 3: 
         printf("Enter volume level L in dB: "); 
         if (!read_number(&input)) { 
            printf("Invalid dB level.\n"); 
            break; 
         }
         result = pow(10.0, input/10.0); 
         printf("Power ratio P2/P1 = %.6f\n", result); 
         break; 
      case 4: 
         printf("Enter a level L in dB: "); 
         if (!read_number(&input)) { 
            printf("Invalid dB level.\n"); 
            break; 
         }
         result = pow(10.0, input / 20.0); 
         printf("Amplitude ratio A2/A1 = %.6f\n", result);
         break; 
      case 5: 
         // Exit menu item
         break;
      default: 
         break; 
   }

   printf("Returning to the main menu...\n\n");

}

// Reference material: 
// https://www.rapidtables.com/electric/decibel.html