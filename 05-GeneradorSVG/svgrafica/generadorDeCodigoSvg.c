#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "generadorDeCodigoSvg.h"

void generarCodigoSvg(Nodo **arboles) {
    
    for (int i = 0; i < cantidad; i++) {
        imprimirFigura(arboles[i]);
    }
    printf("</svg>\n");
}



void imprimirFigura(Nodo* raiz) {
    char* fig = raiz->valor.cadena;
    if (strcmp(fig, "LIENZO") == 0){
        Nodo* nodoTemp = raiz->siguiente;               //Inicio del segundo nodo dado que el primero contiene la unidad de medida
        int ancho = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int alto = nodoTemp->valor.entero;
        imprimirLienzo(ancho, alto);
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
        imprimirRectangulo(x, y, ancho, alto, color);
    }else if (strcmp(fig, "C") == 0){
        Nodo* nodoTemp = raiz;  
        int cx = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int cy = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        int radio = nodoTemp->valor.entero;
        nodoTemp = nodoTemp->siguiente;
        char* color = nodoTemp->valor.cadena;
        imprimirCirculo(cx, cy, radio, color);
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
        imprimirElipse(cx, cy, rx, ry, color);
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
        imprimirLinea(x1, y1, x2, y2, grosor, color); 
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
        imprimirTexto(x, y, tamano, color, contenido);
    }
}


// Función para imprimir el lienzo
void imprimirLienzo(int ancho, int alto){
    printf("<svg width=\"%d%s\" height=\"%d%s\">\n", ancho, lienzoGlobal.unidad, alto, lienzoGlobal.unidad);
}

// Función para imprimir el rectángulo
void imprimirRectangulo(int x, int y, int ancho, int alto, char* color) {
    printf("<rect x=\"%d%s\" y=\"%d%s\" width=\"%d%s\" height=\"%d%s\" fill=\"%s\" />\n", 
            x, lienzoGlobal.unidad, y, lienzoGlobal.unidad, ancho, lienzoGlobal.unidad, alto, lienzoGlobal.unidad, color);
}

// Función para imprimir el círculo
void imprimirCirculo(int cx,int cy,int radio,char* color) {
    printf("<circle cx=\"%d%s\" cy=\"%d%s\" r=\"%d%s\" fill=\"%s\" />\n", 
            cx, lienzoGlobal.unidad, cy, lienzoGlobal.unidad, radio, lienzoGlobal.unidad, color);
}

// Función para imprimir la elipse
void imprimirElipse(int cx, int cy, int rx, int ry, char* color) {
    printf("<ellipse cx=\"%d%s\" cy=\"%d%s\" rx=\"%d%s\" ry=\"%d%s\" fill=\"%s\" />\n", 
            cx, lienzoGlobal.unidad, cy, lienzoGlobal.unidad, rx, lienzoGlobal.unidad, ry, lienzoGlobal.unidad, color);
}

// Función para imprimir la línea
void imprimirLinea(int x1, int y1, int x2, int y2, int grosor, char* color) {
    printf("<line x1=\"%d%s\" y1=\"%d%s\" x2=\"%d%s\" y2=\"%d%s\" stroke=\"%s\" stroke-width=\"%d%s\" />\n", 
            x1, lienzoGlobal.unidad, y1, lienzoGlobal.unidad, x2, lienzoGlobal.unidad, y2, lienzoGlobal.unidad, color, grosor, lienzoGlobal.unidad);
}

// Función para imprimir el texto
void imprimirTexto(int x, int y, int tamano, char* color, char* contenido) {
    printf("<text x=\"%d%s\" y=\"%d%s\" font-size=\"%d%s\" fill=\"%s\">%s</text>\n", 
            x, lienzoGlobal.unidad, y, lienzoGlobal.unidad, tamano, lienzoGlobal.unidad, color, contenido);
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



//SE IMPLEMENTARIA EN EL PARSER

void agregarRaiz(Nodo **arboles, int *capacidad, int *tamano, Nodo* raiz) {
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

*/