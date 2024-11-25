#include "ManejadorDeErrores.h"
#include <stdio.h>
#include <stdlib.h>

Figura* figuraInicial = NULL;

static int indiceErroresSemanticos = 0; //No se porqué estaba como EXTERN en ManejadorDeErrores.h -.-

void errorLexico(const char* mensajeError, int linea, int columna){
    printf("Error lexico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    liberarFigura(figuraInicial);
    exit(EXIT_FAILURE);
}

void errorSintactico(const char* mensajeError, int linea, int columna) {
    printf("Error sintactico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    liberarFigura(figuraInicial);
    exit(EXIT_FAILURE);
}

void errorSemantico(const char* mensajeError, int linea, int columna) {
    printf("Error semantico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    indiceErroresSemanticos = 1;
    //exit(EXIT_FAILURE);
}

void errorSemanticoLienzo(const char* mensajeError, int linea, int columna) {
    printf("Error semantico: %s en linea %d, columna %d\n", mensajeError, linea, columna);
    liberarFigura(figuraInicial);
    exit(EXIT_FAILURE);
}

// Verifica si hay errores semanticos acumulados y termina el programa si es necesario
void verificarErroresSemanticos() {
    if (indiceErroresSemanticos != 0) {
        liberarFigura(figuraInicial);
        exit(EXIT_FAILURE); // Finaliza la ejecución
    }
}

void liberarFigura(Figura* figura) {
    while (figura != NULL) {
        Figura* siguiente = figura->siguiente;
        
       // Libera los strings
        if (figura->tipo == TEXTO && figura->propiedades.texto.contenido != NULL) {
            free((void*)figura->propiedades.texto.contenido);
        }
        if (figura->tipo == RECTANGULO || figura->tipo == CIRCULO || 
            figura->tipo == ELIPSE || figura->tipo == LINEA || figura->tipo == TEXTO) {
            if (figura->propiedades.rectangulo.color != NULL) {
                free((void*)figura->propiedades.rectangulo.color);
            }
        }

        free(figura);
        figura = siguiente;
    }
}
