#include "globals.h"
#include <stdio.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 10

Lienzo lienzoGlobal = {
    .unidad = "px",       // Unidad de medida (por ejemplo, "cm" o "px")
    .coordenadaX = 1000,  // Coordenada X inicial
    .coordenadaY = 1000   // Coordenada Y inicial
};


Nodo **arboles = NULL;  // Inicializacion de los árboles
int capacidad = 0;      // Capacidad inicial
int cantidad = 0;       // Cantidad inicial


//Antes que nada inicializar el arbol
void inicializarArboles(void) {
    // Inicializar el arreglo de arboles con una capacidad inicial
    capacidad = INITIAL_CAPACITY; // Por ejemplo, 10 arboles iniciales
    cantidad = 0;   // Empezamos con 0 arboles
    arboles = (Nodo**)malloc(sizeof(Nodo*) * capacidad);
    for (int i = 0; i < capacidad; i++) {
        arboles[i] = NULL; // Inicializamos todos los punteros a NULL
    }
}

//Funcion para liberar recursos al final del main
//SERIA BUENO AL FINAL DE LA TRADUCCION (siempre y cuando no haya ningun error) LIBERAR LOS RECURSOS USADOS EN EL ARBOL SINTACTICO
//SE IMPLEMENTARIA AL FINALIZAR EL MAIN (A CONTINUACION DEL GENERADOR DE CODIGO)

void liberarArboles(Nodo **arboles) {
    for (int i = 0; i < cantidad; i++) {
        if (arboles[i] != NULL) {
            liberarLista(arboles[i]);  
        }
    }
    free(arboles);
}


void liberarLista(Nodo* raiz) {
    while (raiz != NULL) {
        Nodo* siguiente = raiz->siguiente;  
        liberarNodo(raiz);                  
        raiz = siguiente;                   
    }
}


void liberarNodo(Nodo* nodo) {
    if (nodo == NULL) return;

    if (nodo->valor.cadena != NULL) {         //Probar si funciona desconozco como maneja el tema de la union
        free(nodo->valor.cadena); 
    }

    free(nodo);
}

