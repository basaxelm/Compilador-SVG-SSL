#include <stdio.h>
#include <stdlib.h>
#include "GeneradorDeCodigo.h"

//Prototipos
static void imprimirFigura(Figura* figura, char* unidad);
static void imprimirLienzo(int ancho, int alto, char* unidad);
static void imprimirRectangulo(int x, int y, int ancho, int alto, const char* color, char* unidad);
static void imprimirCirculo(int cx, int cy, int radio, const char* color, char* unidad);
static void imprimirElipse(int cx, int cy, int rx, int ry, const char* color, char* unidad);
static void imprimirLinea(int x1, int y1, int x2, int y2, int grosor, const char* color, char* unidad);
static void imprimirTexto(int x, int y, int tamano, const char* color, const char* contenido, char* unidad);

void generarCodigoSvg(Figura* listaFiguras, int ancho, int alto, char* unidad) {
    printf("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    imprimirLienzo(ancho, alto, unidad);

    Figura* figuraActual = listaFiguras;
    while (figuraActual != NULL) {
        imprimirFigura(figuraActual, unidad);
        figuraActual = figuraActual->siguiente;
    }
    printf("</svg>\n");
}

static void imprimirFigura(Figura* figura, char* unidad) {
    switch (figura->tipo) {
        case RECTANGULO:
            imprimirRectangulo(figura->propiedades.rectangulo.x, figura->propiedades.rectangulo.y,
                               figura->propiedades.rectangulo.ancho, figura->propiedades.rectangulo.alto,
                               figura->propiedades.rectangulo.color, unidad);
            break;
        case CIRCULO:
            imprimirCirculo(figura->propiedades.circulo.cx, figura->propiedades.circulo.cy,
                           figura->propiedades.circulo.radio, figura->propiedades.circulo.color, unidad);
            break;
        case ELIPSE:
            imprimirElipse(figura->propiedades.elipse.cx, figura->propiedades.elipse.cy,
                          figura->propiedades.elipse.rx, figura->propiedades.elipse.ry,
                          figura->propiedades.elipse.color, unidad);
            break;
        case LINEA:
            imprimirLinea(figura->propiedades.linea.x1, figura->propiedades.linea.y1,
                          figura->propiedades.linea.x2, figura->propiedades.linea.y2,
                          figura->propiedades.linea.grosor, figura->propiedades.linea.color, unidad);
            break;
        case TEXTO:
            imprimirTexto(figura->propiedades.texto.x, figura->propiedades.texto.y,
                          figura->propiedades.texto.tamanio, figura->propiedades.texto.color,
                          figura->propiedades.texto.contenido, unidad);
            break;
        default:
            // Mmmm, no se poner, xq se supone q nunca va a llegar acá Xd
            break;
    }
}

static void imprimirLienzo(int ancho, int alto, char* unidad){
    printf("<svg width=\"%d%s\" height=\"%d%s\" xmlns=\"http://www.w3.org/2000/svg\">\n", ancho, unidad, alto, unidad);
}

static void imprimirRectangulo(int x, int y, int ancho, int alto, const char* color, char* unidad) {
    printf("  <rect x=\"%d%s\" y=\"%d%s\" width=\"%d%s\" height=\"%d%s\" fill=\"%s\" />\n", 
            x, unidad, y, unidad, ancho, unidad, alto, unidad, color);
}

static void imprimirCirculo(int cx, int cy, int radio, const char* color, char* unidad) {
    printf("  <circle cx=\"%d%s\" cy=\"%d%s\" r=\"%d%s\" fill=\"%s\" />\n", 
            cx, unidad, cy, unidad, radio, unidad, color);
}

static void imprimirElipse(int cx, int cy, int rx, int ry, const char* color, char* unidad) {
    printf("  <ellipse cx=\"%d%s\" cy=\"%d%s\" rx=\"%d%s\" ry=\"%d%s\" fill=\"%s\" />\n", 
            cx, unidad, cy, unidad, rx, unidad, ry, unidad, color);
}

static void imprimirLinea(int x1, int y1, int x2, int y2, int grosor, const char* color, char* unidad) {
    printf("  <line x1=\"%d%s\" y1=\"%d%s\" x2=\"%d%s\" y2=\"%d%s\" stroke=\"%s\" stroke-width=\"%d%s\" />\n", 
            x1, unidad, y1, unidad, x2, unidad, y2, unidad, color, grosor, unidad);
}

static void imprimirTexto(int x, int y, int tamano, const char* color, const char* contenido, char* unidad) {
    printf("  <text x=\"%d%s\" y=\"%d%s\" font-size=\"%d%s\" fill=\"%s\">%s</text>\n", 
            x, unidad, y, unidad, tamano, unidad, color, contenido);
}

void liberarFigura(Figura* figura) {
    while (figura != NULL) {
        Figura* siguiente = figura->siguiente;
        
        // Libera los strings
        /*if (figura->tipo == TEXTO && figura->propiedades.texto.contenido != NULL) {
            free(figura->propiedades.texto.contenido);
        }
        if (figura->tipo == RECTANGULO || figura->tipo == CIRCULO || 
            figura->tipo == ELIPSE || figura->tipo == LINEA || figura->tipo == TEXTO) {
            if (figura->propiedades.rectangulo.color != NULL) {
                free(figura->propiedades.rectangulo.color);
            }
        }*/

        free(figura);
        figura = siguiente;
    }
}