/* Grupo 04 
 * TP 1
 * 2024
 */

#include <stdio.h>
#include "conversion.h"
#include <math.h>
#include <assert.h>

int controlDeError(double num1, double num2) {
    double val = fabs(num1-num2);
    printf("\n num1: %f", num1);
    printf("\n num2: %f", num2);
    printf("\n val: %f",val);
    printf("\n------");

    return val < 0.01;
}

int main_conversionTest(void) {

    /*=================Celsius====================*/
    assert(controlDeError(Celsius(0), -17.77777)); 
    assert(controlDeError(Celsius(300), 148.888));
    assert(controlDeError(Celsius(150), 65.5555));
    /*=================FAHRENHEIT====================*/
    assert(controlDeError(Fahrenheit(0), 32));
    assert(controlDeError(Fahrenheit(100), 212));
    assert(controlDeError(Fahrenheit(50), 122));
    return 0;
}
