#include "ManejadorDeErrores.h"
#include <stdio.h>
#include <stdlib.h>

void errorSintactico(const char* mensajeError) {
    printf("Error sintactico: %s en linea %d, columna %d\n", 
           mensajeError, tokenActual.linea, tokenActual.columna);
    exit(EXIT_FAILURE);
}

void errorSemantico(const char* mensajeError) {
    printf("Error semantico: %s en linea %d, columna %d\n", 
           mensajeError, tokenActual.linea, tokenActual.columna);
    exit(EXIT_FAILURE);
}