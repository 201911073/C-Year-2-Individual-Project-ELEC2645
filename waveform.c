#include <stdio.h> 
#include <math.h> 

#include "waveform.h"
#include "input.h"
#include "log.h"

#define MAX_SAMPLES 1000 // Max # of samples to generate

// Produce digital audio signal 

void generate_waveform(void)
{ 
   double ampltiude, frequency, fs; 
   int N, type; 
   char choice; 

   // Allow user to cancel before entering parameters
   printf("\n\tWAVEFORM GENERATOR\n");
   printf("\t------------------\n\n");

   printf("Would you like to continue (Y/N): ");
   if (scanf(" %c", &choice) == 'N' || choice == 'n') { 
      return;  
   }

   // Waveform selection menu 
   printf("Select a waveform type: \n");
   printf("1. Sine wave\n");
   printf("2. Square wave\n");
   printf("3. Triangle wave\n");
   printf("Enter a choice (1-3): ");   
   scanf("%d", &type);
   
   // Basic range check on waveform type
   if (type > 3 || type < 1 ) { 
      printf("Invalid waveform type.\n");
      log_menu_selection(1, "Waveform Generator - Waveform Type Out of Range", "ERROR");
      return; 
   }

   // ---- USER INPUT ----
   
   printf("Enter amplitude (e.g. 1.0): ");
   if (scanf("%lf", &ampltiude) != 1) { 
      printf("Invalid ampltiude.\n"); 
      log_menu_selection(1, "Waveform Generator - Invalid Amplitude Input", "ERROR");
      return; 
   }
   
   // clear leftover characters after scanf to avoid interfering with later calls
   int c; 
   while ((c = getchar()) != '\n' && c != EOF) {}

   //printf("Enter frequency in Hz (e.g. 440): ");
   if (!read_double_line("Enter frequency in Hz (e.g. 440): ", &frequency) || frequency < 0.0) { 
      log_menu_selection(1, "Waveform Generator - Invalid Frequency Input", "ERROR");
      printf("Invalid frequency input, returning to main menu...\n");
      return; 
   }
   
   printf("Enter sampling frequency (e.g. 44100): ");
   scanf("%lf", &fs); 

   printf("Enter number of samples (max %d): ", MAX_SAMPLES);
   scanf("%d", &N); 

   // Protect against invaliud sample counts
   if (N <= 0 || N > MAX_SAMPLES) { 
      printf("Invalid sample count. Must be between 1 and %d.\n", MAX_SAMPLES);
      return; 
   }

   // Sampling frequency must be positive
   if (fs <= 0) { 
      printf("Sampling frequency must be positive.\n"); 
      return; 
   }

   // ---- WAVE GENERATION ---- 

   double samples[MAX_SAMPLES]; // Fixed buffer size

   for (int n = 0; n < N; n++) { 
      double t = (double)n / fs; 
      double sine = sin(2 * M_PI * frequency * t);

      switch (type) { 
         case 1: 
            // Pure sine wave: A * sin(2 * pi * rt)
            samples[n] = ampltiude * sine; 
            break; 
         case 2: 
            // Square wave: Sign of sine scaled by the ampltiude
            samples[n] = (sine >= 0) ? ampltiude : -ampltiude;  
            break; 
         case 3: 
            // Triangle wave: Arcsine of sine scaled to desired amplitude
            samples[n] = (2 * ampltiude / M_PI) * asin(sine); 
            break; 
      }
   }

   // ---- OUTPUT ----

   // Only print first 10 samples for readability
   printf("\nFirst 10 samples:\n\n");
   printf("Item\t\tSample\n");

   int limit = (N < 10) ? N : 10; // If N < 10, print N, else '?' print only 10. 

   for (int n = 0; n < limit; ++n) { 
      printf("%-.2d\t\t%lf\n", n, samples[n]); 
   }

   printf("\nWaveform generation has finished. Returning to the main menu...\n"); 

}