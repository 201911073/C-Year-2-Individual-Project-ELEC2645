#ifndef FILTER_H
#define FILTER_H 

typedef enum { 
   FILTER_LOW_PASS, 
   FILTER_HIGH_PASS
} filter_type; 

void design_filter();

#endif // FILTER_H