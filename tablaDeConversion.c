#include <stdio.h>
#include "conversion.h"


int main (void) {
    const int LOWER = 0;
    const int UPPER = 300;
    const int STEP = 20;

    printf("Fahrenheit Celsius\n");
    printf("---------  ------\n");

    for(int fahr = LOWER; fahr <= UPPER; fahr = fahr + STEP){
        printf("%3d      %6.1f\n", fahr ,Celsius(fahr));
    }

}