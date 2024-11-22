#include "ManejadorDeErrores.h"
#include <stdio.h>
#include <stdlib.h>


extern Token tokenActual;

int indiceErroresSemanticos = 0;

void errorLexico(const char* mensajeError){
    printf("Error lexico: %s en linea %d, columna %d\n", 
           mensajeError, tokenActual.linea, tokenActual.columna);
    exit(EXIT_FAILURE);
}

void errorSintactico(const char* mensajeError) {
    printf("Error sintactico: %s en linea %d, columna %d\n", 
           mensajeError, tokenActual.linea, tokenActual.columna);
    exit(EXIT_FAILURE);
}

void errorSemantico(const char* mensajeError) {
    printf("Error semantico: %s en linea %d, columna %d\n", 
           mensajeError, tokenActual.linea, tokenActual.columna);
    indiceErroresSemanticos = 1;
    //exit(EXIT_FAILURE);
}

// Verifica si hay errores semanticos acumulados y termina el programa si es necesario
void verificarErroresSemanticos() {
    if (indiceErroresSemanticos != 0) {
        exit(EXIT_FAILURE); // Finaliza la ejecución
    }
}