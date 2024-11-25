#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Scanner.h"

#define MAX_LENGTH 25
#define INITIAL_CAPACITY 10



typedef union {
    int entero;
    char* cadena;
} ValorToken;

typedef struct {
    ValorToken valor;;
    Nodo *siguiente;
} Nodo;

typedef Nodo *Raiz;

//Datos necesarios para ela estructura dinamica
Nodo **arboles [MAX_LENGTH];        // ** de esta forma puedo trabajar con arrays dinamicos, mi lista debe ser de puntero(NodoRaiz)
int capacidad = INITIAL_CAPACITY;  
int cantidad = 0;

typedef struct {
    char* unidad;
    int coordenadaX;
    int coordenadaY;
} Lienzo;


//ejemplo de lienzo por defecto modificar valores a gusto, 
Lienzo lienzoGlobal = {
    .unidad = "px",       // Unidad de medida (por ejemplo, "cm" o "px")
    .coordenadaX = 1000,   // Coordenada X inicial
    .coordenadaY = 1000    // Coordenada Y inicial
};

//DEFINIR PREVIAMENTE EN EL PARSER UNA VARIABLE y pasarla a la funcion generarCodigoSvg
//char* unidadDeMedida = lienzoGlobal.unidad;

void generarCodigoSvg(Nodo **arboles , int cantidad, char* unidad);
void imprimirFigura(Raiz raiz, char* unidad);
void imprimirLienzo(int ancho, int alto, char* unidad);
void imprimirRectangulo(int x, int y, int ancho, int alto, char* color, char* unidad);
void imprimirCirculo(int cx,int cy,int radio,char* color,char* unidad);
void imprimirElipse(int cx, int cy, int rx, int ry, char* color, char* unidad);
void imprimirLinea(int x1, int y1, int x2, int y2, int grosor, char* color, char* unidad);
void imprimirTexto(int x, int y, int tamano, char* color, char* contenido, char* unidad);




void generarCodigoSvg(Nodo **arboles, int cantidad, char* unidad) {
    
    for (int i = 0; i < cantidad; i++) {
        imprimirFigura(arboles[i], unidad);
    }
    printf("</svg>\n");
}



void imprimirFigura(Raiz raiz, char* unidad) {
    char* fig = raiz->valor.cadena;
    if (strcmp(fig, "LIENZO") == 0){
        Nodo* nodoTemp = raiz->siguiente;               //Inicio del segundo nodo dado que el primero contiene la unidad de medida
        int ancho = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int alto = nodoTemp->valor.entero;
        imprimirLienzo(ancho, alto, unidad);
    }else if (strcmp(fig, "R") == 0){
        Nodo* nodoTemp = raiz;  
        int x = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int y = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int ancho = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int alto = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        char* color = nodoTemp->valor.cadena;
        imprimirRectangulo(x, y, ancho, alto, color, unidad);
    }else if (strcmp(fig, "C") == 0){
        Nodo* nodoTemp = raiz;  
        int cx = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int cy = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int radio = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        char* color = nodoTemp->valor.cadena;
        imprimirCirculo(cx, cy, radio, color, unidad);
    }else if (strcmp(fig, "E") == 0){
        Nodo* nodoTemp = raiz;  
        int cx = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int cy = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int rx = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int ry = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        char* color = nodoTemp->valor.cadena;
        imprimirElipse(cx, cy, rx, ry, color, unidad);
    }else if (strcmp(fig, "L") == 0){
        Nodo* nodoTemp = raiz;
        int x1 = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int y1 = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int x2 = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int y2 = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int grosor = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        char* color = nodoTemp->valor.cadena;
        imprimirLinea(x1, y1, x2, y2, grosor, color, unidad); 
    }else if (strcmp(fig, "T") == 0) {
        Nodo* nodoTemp = raiz;
        int x = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int y = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int tamano = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        char* color = nodoTemp->valor.cadena;
        nodoTemp = nodoTemp->siguiente;
        char* contenido = nodoTemp->valor.cadena;
        imprimirTexto(x, y, tamano, color, contenido, unidad);
    }
}


// Función para imprimir el lienzo
void imprimirLienzo(int ancho, int alto, char* unidad){
    printf("<svg width=\"%d%s\" height=\"%d%s\">\n", ancho, unidad, alto, unidad);
}

// Función para imprimir el rectángulo
void imprimirRectangulo(int x, int y, int ancho, int alto, char* color, char* unidad) {
    printf("<rect x=\"%d%s\" y=\"%d%s\" width=\"%d%s\" height=\"%d%s\" fill=\"%s\" />\n", 
            x, unidad, y, unidad, ancho, unidad, alto, unidad, color);
}

// Función para imprimir el círculo
void imprimirCirculo(int cx,int cy,int radio,char* color,char* unidad) {
    printf("<circle cx=\"%d%s\" cy=\"%d%s\" r=\"%d%s\" fill=\"%s\" />\n", 
            cx, unidad, cy, unidad, radio, unidad, color);
}

// Función para imprimir la elipse
void imprimirElipse(int cx, int cy, int rx, int ry, char* color, char* unidad) {
    printf("<ellipse cx=\"%d%s\" cy=\"%d%s\" rx=\"%d%s\" ry=\"%d%s\" fill=\"%s\" />\n", 
            cx, unidad, cy, unidad, rx, unidad, ry, unidad, color);
}

// Función para imprimir la línea
void imprimirLinea(int x1, int y1, int x2, int y2, int grosor, char* color, char* unidad) {
    printf("<line x1=\"%d%s\" y1=\"%d%s\" x2=\"%d%s\" y2=\"%d%s\" stroke=\"%s\" stroke-width=\"%d%s\" />\n", 
            x1, unidad, y1, unidad, x2, unidad, y2, unidad, color, grosor, unidad);
}

// Función para imprimir el texto
void imprimirTexto(int x, int y, int tamano, char* color, char* contenido, char* unidad) {
    printf("<text x=\"%d%s\" y=\"%d%s\" font-size=\"%d%s\" fill=\"%s\">%s</text>\n", 
            x, unidad, y, unidad, tamano, unidad, color, contenido);
}









//POSIBLE FUNCION PARA AGREGAR UNA FIGURA AL ARRAY


//Al crear el lienzo establecer la cantidad inicial de memoria reservada para el array(capacidad), iniciando la cantidad con 10

/*
Nota: 
- Problema desperdcio de memoria:  Me puse a pensar que si definimos el array de figuras con una cantidad de 100, si al usuario se le ocurre 
dibujar solo una figura habria desperdicio de memoria (no es una locura pero es desperdicio al fin y al cabo).
- Problema de limitacion de uso: Ahora bien si definimos una cantidad de 50 para reducir este podible desperdicio, limitamos la cantidad de definiciones a 50 figura.
- Problema de rendimiento: Si quisiera resolverlo con arrays dinamicos podria pensar en solicitar memoria por cada figura nueva, pero si la capacidad inicial fuese 50, 
y la cantidad de figuras fuese 100, no seria lo ideal solicitar memoria 50 veces.
- Solucion: se podria establecer una capacidad inicial de 10, y en caso de necesitar mas espacio, en lugar de solicitar memoria para 1 figura, solicito para 10,
de esta forma en el peor de los casos estaria desperdiciando 9 espacios de memoria. EN BASE A ESTO DISEÑE agregarFigura().
*/


//SE IMPLEMENTARIA EN EL PARSER

void agregarRaiz(Nodo **arboles, int *capacidad, int *tamano, Raiz raiz) {
    // Verificar si hay espacio suficiente en el arreglo de punteros
    if (*tamano >= *capacidad) {
        // Si no hay espacio, aumentar la capacidad en 10
        *capacidad += 10;

        // Redimensionar el arreglo de punteros para almacenar más nodos
        *arboles = (Nodo**)realloc(*arboles, *capacidad * sizeof(Nodo*));

        // Verificar si realloc falló
        if (*arboles == NULL) {
            //VER COMO MANEJAR EL ERROR           <<<<<---------------------===============
        }
    }
    (arboles)[*tamano] = raiz;
    // Incrementar el tamaño del arreglo (cantidad de punteros almacenados)
    (*tamano)++;
}






//SERIA BUENO AL FINAL DE LA TRADUCCION (siempre y cuando no haya ningun error) LIBERAR LOS RECURSOS USADOS EN EL ARBOL SINTACTICO
//SE IMPLEMENTARIA AL FINALIZAR EL MAIN (A CONTINUACION DEL GENERADOR DE CODIGO)



void liberarArboles(Nodo **arboles, int tamano) {
    for (int i = 0; i < tamano; i++) {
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

    if (nodo->valor.cadena != NULL) {         //Ir liberando cada elemento de la estructura, asi mismo analizar si almacena un int o char*
        free(nodo->valor.cadena); 
    }

    free(nodo);
}

