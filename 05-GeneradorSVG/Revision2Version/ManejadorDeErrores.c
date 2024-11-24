#include "ManejadorDeErrores.h"
#include "Scanner.h"
#include "Parser.h"
#include <stdio.h>
#include <stdlib.h>

//extern Token tokenActual;

static int indiceErroresSemanticos = 0; //No se porqué estaba como EXTERN en ManejadorDeErrores.h -.-

void errorLexico(const char* mensajeError, int linea, int columna){
    printf("Error lexico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    exit(EXIT_FAILURE);
}

void errorSintactico(const char* mensajeError, int linea, int columna) {
    printf("Error sintactico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    exit(EXIT_FAILURE);
}

void errorSemantico(const char* mensajeError, int linea, int columna) {
    printf("Error semantico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    indiceErroresSemanticos = 1;
    //exit(EXIT_FAILURE);
}

void errorSemanticoLienzo(const char* mensajeError, int linea, int columna) {
    printf("Error semantico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    indiceErroresSemanticos = 1;
    exit(EXIT_FAILURE);
}

// Verifica si hay errores semanticos acumulados y termina el programa si es necesario
void verificarErroresSemanticos() {
    if (indiceErroresSemanticos != 0) {
        exit(EXIT_FAILURE); // Finaliza la ejecución
    }
}