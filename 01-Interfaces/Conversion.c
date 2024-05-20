/* Grupo 04 
 * TP 1
 * 2024
 */

#include "Conversion.h"

double Celsius(double f){ //Fahrenheit a Celsius
    return (5.0/9.0)*(f-32);
}


double Fahrenheit(double c){ //Celsius a Fahrenheit
    return ((9.0/5.0)*c + 32);
}