#ifndef GENERADOR_CODIGO_H
#define GENERADOR_CODIGO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "globals.h"  // Incluir el archivo de globales

// Definir las funciones para generar el código SVG
void generarCodigoSvg(Nodo **arboles);
void imprimirFigura(Nodo* raiz);
void imprimirLienzo(int ancho, int alto);
void imprimirRectangulo(int x, int y, int ancho, int alto, char* color);
void imprimirCirculo(int cx, int cy, int radio, char* color);
void imprimirElipse(int cx, int cy, int rx, int ry, char* color);
void imprimirLinea(int x1, int y1, int x2, int y2, int grosor, char* color);
void imprimirTexto(int x, int y, int tamano, char* color, char* contenido);

#endif 