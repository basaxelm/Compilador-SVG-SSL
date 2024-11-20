#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Scanner.h"

#define INITIAL_CAPACITY 10
#define MAX_CANVAS_WIDTH 1000       //modificar valores si se cree necesario
#define MAX_CANVAS_HEIGHT 1000

/* Estructuras a utilizar para el parser y el arbol */
 
    // Nodos y tokens
typedef struct {
    ValorToken valor;
    struct Nodo *siguiente;
} Nodo;

Nodo **arboles;
int capacidad = INITIAL_CAPACITY;
int tamanio = 0;

char* unidadDeMedida;

static Token actual;
static Token siguiente;

typedef struct {
    char* unidad;
    int coordenadaX;
    int coordenadaY;
} Lienzo;

Lienzo lienzoGlobal = {
    .unidad = "px",       // Unidad de medida (por ejemplo, "cm" o "px")
    .coordenadaX = 1000,   // Coordenada X inicial
    .coordenadaY = 1000    // Coordenada Y inicial
};




void analizadorSemantico(Nodo*);









void analizadorSemantico(Nodo* raiz){
    char* figura = raiz->valor.cadena;
    Nodo* nodoTemp = raiz->siguiente; 

    if (strcmp(figura, "LIENZO") == 0) {
        nodoTemp = nodoTemp->siguiente; //se ignora el primero(unidad)
        int coordX = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int coordY = nodoTemp->valor.entero;

        verificarLimitesDeLienzo(coordX, coordY);
    } else {
        //Leer coordenadas iniciales
        nodoTemp = nodoTemp->siguiente;
        int x = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int y = nodoTemp->valor.entero;

        // Verificar que las coordenadas iniciales estén dentro del lienzo
        verificarCoordenadas(x, y, figura);

        if (strcmp(figura, "C") == 0) {
            int radio = nodoTemp->valor.entero;
            verificarCirculo(x, y, radio);

        } else if (strcmp(figura, "R") == 0) {
            int ancho = nodoTemp->valor.entero;
            nodoTemp = nodoTemp->siguiente;
            int alto = nodoTemp->valor.entero;
            verificarRectangulo(x, y, ancho, alto);

        } else if (strcmp(figura, "E") == 0) {
            int radioX = nodoTemp->valor.entero;
            nodoTemp = nodoTemp->siguiente;
            int radioY = nodoTemp->valor.entero;
            verificarElipse(x, y, radioX, radioY);

        } else if (strcmp(figura, "L") == 0) {
            int x2 = nodoTemp->valor.entero;
            nodoTemp = nodoTemp->siguiente;
            int y2 = nodoTemp->valor.entero;
            verificarLinea(x, y, x2, y2);

        } else if (strcmp(figura, "T") == 0) {
            // Solo verificar coordenadas iniciales
            verificarCoordenadas(x, y, figura);

        }
    }


}


void verificarLimitesDeLienzo(int coordX, int coordY) {
    if (coordX > MAX_CANVAS_WIDTH || coordY > MAX_CANVAS_HEIGHT) {
        errorLimitesDelLienzo();    //funcion que informa error al excederse de los limites en la figura tamanio+1
    }
}


void verificarCoordenadas(int x, int y, const char* figura) {
    if (x > lienzoGlobal.coordenadaX || y > lienzoGlobal.coordenadaY) {
        errorCoordenadasFigura(figura); //error que informa figura figura por fuera del lienzo en figura tamano+1
    }
}

void verificarCirculo(int x, int y, int radio) {
    if (x - radio < 0 || x + radio > lienzoGlobal.coordenadaX || 
        y - radio < 0 || y + radio > lienzoGlobal.coordenadaY) {
        errorTamanioCirculo();
    }
}

void verificarRectangulo(int x, int y, int ancho, int alto) {
    if (x + ancho > lienzoGlobal.coordenadaX || 
        y + alto > lienzoGlobal.coordenadaY) {
        errorTamanioRectangulo();
    }
}

void verificarElipse(int x, int y, int radioX, int radioY) {
    if (x - radioX < 0 || x + radioX > lienzoGlobal.coordenadaX || 
        y - radioY < 0 || y + radioY > lienzoGlobal.coordenadaY) {
        errorTamanioElipse();
    }
}

void verificarLinea(int x1, int y1, int x2, int y2) {
    if (//x1 > lienzoGlobal.coordenadaX || 
       // y1 > lienzoGlobal.coordenadaY || 
        x2 > lienzoGlobal.coordenadaX || 
        y2 > lienzoGlobal.coordenadaY) {
        errorTamanioLinea();
    }
}




