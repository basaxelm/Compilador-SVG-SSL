#include <stdio.h>
#include <string.h>
#include "histograma.h"
#include "graficador.h"

//Variable global que será utilizada en otros archivos, por ej.: histograma-1-enum-switch.c
int palabras[MAXIMA_LONGITUD + 1];

int main(int argc, char *argv[]) {

    //Este mensaje le aparecerá al usuario, a modo de guia, cuando no ingrese
    //los argumentos que son necesarios para que el programa arranque.
    if (argc != 3) {
        printf("==============================================================\n");
        printf("Ingrese en consola la implementacion y orientacion deseada.\n");
        printf("==============================================================\n");
        printf("Implementaciones disponibles: enum-switch, goto, rec, x\n");
        printf("Orientaciones disponibles: horizontal, vertical\n");
        printf("==============================================================\n");
        return 1;
    }

    if (strcmp(argv[1], "enum-switch") == 0) {
        histograma_enum_switch(palabras);
    } else if (strcmp(argv[1], "goto") == 0) {
        histograma_goto(palabras);
    } else if (strcmp(argv[1], "rec") == 0) {
        histograma_rec(palabras);
    } else if (strcmp(argv[1], "x") == 0) {
        histograma_x(palabras);
    } else {
        printf("Implementacion no valida: %s\n", argv[1]);
        return 1;
    }

    if (strcmp(argv[2], "horizontal") == 0) {
        graficar_histograma_horizontal(palabras);
    } else if (strcmp(argv[2], "vertical") == 0) {
        graficar_histograma_vertical(palabras);
    } else {
        printf("Orientacion no valida: %s\n", argv[2]);
        return 1;
    }

    return 0;
}
