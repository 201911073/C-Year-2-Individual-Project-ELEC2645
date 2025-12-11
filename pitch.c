#include <stdio.h> 
#include <math.h>

#include "pitch.h"


// Convert a MIDI note number to its frequency in Hz 
double freq_from_midi(int midi_note)
{
   return 440 * pow(2.0, (midi_note - 69) / 12.0); 
}

void detect_pitch(void)
{ 
   // Note names for one octave, indexed via MIDI note % 12
   const char *note_names[] = { 
      "C", "C#", "D", "D#", "E", "F", 
      "F#", "G", "G#", "A", "A#", "B",
   };

   double freq, midi_float, ref_freq, cents; 
   int midi; 

   printf("\n\t\tPITCH DETECTOR\n");
   printf("\t\t--------------\n\n");
   printf("Enter fundamental frequency in Hz (e.g. 440): ");

   // Basic input validation
   if (scanf("%lf", &freq) != 1) { 
      printf("Invalid input. Returning to main menu...\n");

      int c; 
      while ((c = getchar()) != EOF && c != '\n') {}
      return;  
   }

   // Positive frequency only
   if (freq <= 0.0) { 
      printf("Frequency must be positive.\n");
      return; 
   }

   // Warn if outside typical human hearing range
   if (freq < 20.0 || freq > 20000.0) { 
      printf("Warning: %.2f Hz is outside of hearing range.\n", freq); 
   }

   // Convert frequency to (floating-point) MIDI note number
   // Formula: midi = 69 + 12 * log2(f / 440)
   midi_float = 69.0 + 12 * log(freq / 440.0) / log(2.0); 
   midi = (int)(midi_float + 0.5); 

   if (midi < 0) midi = 0; 
   if (midi > 127) midi = 127; 

   // Get note name and octave from the MIDI number
   int note_index = midi % 12; 
   int octave = (midi / 12) - 1;

   // Compute a reference frequency of the nearest note
   ref_freq = freq_from_midi(midi); 

   // Tuning error in cents: 1200 * log2(f / f_ref)
   cents = 1200.0 * log(freq / ref_freq) / log(2.0); 

   printf("The closest note is: %s%d\n\n", note_names[note_index], octave); 
   printf("Reference f: %.2f Hz\n\n", ref_freq);
   printf("Input f: %.2f Hz\n\n", freq); 

   // Feedback on tuning accuracy
   if (fabs(cents) < 0.5) { 
      printf("Tuning is near perfect! %.2f cents difference.\n", cents); 
   } else if (fabs(cents) > 0) { 
      printf("Tuning: %.2f sharp.\n", cents);
   } else { 
      printf("Tuning %.2f flat\n", cents);
   }

   // Wait for enter so user can read result
   printf("Press ENTER to return to the main menu... \n");
   int c; 
   while ((c = getchar()) != '\n' && c != EOF) {}
   getchar();
}

/*
References: 
https://www.audiolabs-erlangen.de/resources/MIR/FMP/C1/C1S2_MIDI.html#:~:text=For%20example%2C%20the%20concert%20pitch,the%20MIDI%20note%20number%2069%20.
https://www.wikiwand.com/en/articles/Cent_(music)

*/