#ifndef GLOBALES_H
#define GLOBALES_H

#include "scanner.h"

// Lienzo global
typedef struct {
    char* unidad;
    int coordenadaX;
    int coordenadaY;
} Lienzo;

// Definir lienzo global con valores predeterminados
extern Lienzo lienzoGlobal;

// Estructuras para el análisis sintáctico y semántico
/*typedef union {
    int entero;
    char* cadena;
} ValorToken;*/

typedef struct Nodo {
    ValorToken valor;
    struct Nodo *siguiente;
} Nodo;

extern Nodo **arboles;            // Para almacenar árboles de sintaxis o estructuras intermedias
extern int capacidad;             // Capacidad máxima de los árboles
extern int cantidad;              // Cantidad actual de elementos en los árboles


// Funciones que puedes incluir para inicializar y manipular las estructuras globales
void inicializarArboles(void);
void liberarArboles(arboles);

#endif // GLOBALES_H