#include <stdio.h>
#include "histograma.h"

#define NUM_ESTADOS 2
#define NUM_ENTRADAS 4

typedef enum { IN, OUT } Estado;
typedef enum { ESPACIO, NUEVA_LINEA, TABULADOR, OTRO } Entrada;

typedef struct {
    Estado siguiente_estado;
    void (*accion)(int *);
} Transicion;

extern int palabras[MAXIMA_LONGITUD + 1];

void accion_fuera(int *longitud);
void accion_dentro(int *longitud);

Transicion tabla_transiciones[NUM_ESTADOS][NUM_ENTRADAS] = {
    [OUT][ESPACIO]     = {OUT, accion_fuera},
    [OUT][NUEVA_LINEA] = {OUT, accion_fuera},
    [OUT][TABULADOR]   = {OUT, accion_fuera},
    [OUT][OTRO]        = {IN, accion_dentro},
    [IN][ESPACIO]      = {OUT, accion_dentro},
    [IN][NUEVA_LINEA]  = {OUT, accion_dentro},
    [IN][TABULADOR]    = {OUT, accion_dentro},
    [IN][OTRO]         = {IN, accion_dentro}
};

Entrada obtener_entrada(int c) {
    if (c == ' ') 
        return ESPACIO;
    if (c == '\n') 
        return NUEVA_LINEA;
    if (c == '\t') 
        return TABULADOR;
    
    //Si no es ninguno de los anteriores IF's...
    return OTRO;
}

void accion_fuera(int *longitud) {
    if (*longitud > 0 && *longitud <= MAXIMA_LONGITUD) {
        ++palabras[*longitud];
    }
    *longitud = 0;
}

void accion_dentro(int *longitud) {
    ++(*longitud);
}

void histograma_x() {
    int caracter, i;
    Estado estado = OUT;
    int longitud = 0;

    for (i = 0; i <= MAXIMA_LONGITUD; i++)
        palabras[i] = 0;

    while ((caracter = getchar()) != EOF) {
        Entrada entrada = obtener_entrada(caracter);
        Transicion t = tabla_transiciones[estado][entrada];
        t.accion(&longitud);
        estado = t.siguiente_estado;
    }

    //Esto fue agregado porque cuando se lee desde un archivo .txt, la última palabra puede no ser reconocida si el archivo no termina con \n.
    if (estado == IN && longitud <= MAXIMA_LONGITUD) {
        ++palabras[longitud];
    }
}