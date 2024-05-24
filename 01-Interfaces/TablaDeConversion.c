/* Grupo 04 
 * TP 1
 * 2024
 */

#include <stdio.h>
#include "Conversion.h"

// Declaraciones
void PrintFila(double valor, double valorConvertido);
void PrintFilas(double lower, double upper, double step, double (*conversion)(double));
void PrintTablaCelsius(double lower, double upper, double step);
void PrintTablaFahrenheit(double lower, double upper, double step);
void PrintTablas(int lower, int upper, int step);

//Definiciones
void PrintFila(double valor, double valorConvertido){
    printf("%3.1f     %6.1f\n",valor,valorConvertido);
}

void PrintFilas(double lower, double upper, double step, double (*conversion)(double)) {
    for(double valor = lower; valor <= upper; valor = valor + step){
        PrintFila(valor, conversion(valor));
    }
}

void PrintTablaCelsius(double lower, double upper, double step){

    printf("\n\nCelsius   Fahrenheit \n");
    printf("--------------------\n");

    PrintFilas(lower,upper,step,Fahrenheit);

}

void PrintTablaFahrenheit(double lower, double upper, double step){

    printf("\nFahrenheit Celsius\n");
    printf("--------------------\n");

    PrintFilas(lower,upper,step,Celsius);
}

void PrintTablas(int lower, int upper, int step){
    PrintTablaCelsius(lower, upper, step);
    PrintTablaFahrenheit(lower, upper,step);
}

int main(void) {
    const int LOWERF = 0;
    const int UPPERF = 300;
    const int STEPF = 20;

    const int LOWERC = 0;
    const int UPPERC = 100;
    const int STEPC = 10;

    /*printf("Fahrenheit Celsius\n");
    printf("--------------------\n");

    for(int fahr = LOWERF; fahr <= UPPERF; fahr = fahr + STEPF){
        printf("%3d      %6.1f\n", fahr ,Celsius(fahr));
    }

    printf("\n\nCelsius   Fahrenheit \n");
    printf("--------------------\n");

    for(int cels = LOWERC; cels <= UPPERC; cels = cels + STEPC){
        printf("%3d      %6.0f\n", cels ,Fahrenheit(cels));
    }
    */
    
    PrintTablas(0,100,10);

    return 0;
}