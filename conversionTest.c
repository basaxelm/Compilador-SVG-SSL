#include <stdio.h>
#include <assert.h>
#include "conversion.h"

int main (void) {
    assert(Celsius(40) == 4.4);
    printf("Passed");
    return 0;
}