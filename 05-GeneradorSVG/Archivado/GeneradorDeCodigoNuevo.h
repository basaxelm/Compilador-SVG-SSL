#ifndef GENERADOR_DE_CODIGO_NUEVO
#define GENERADOR_DE_CODIGO_NUEVO

#include "Figura.h"

void generarCodigoSvg(Figura* listaFiguras, int ancho, int alto, char* unidad);
void imprimirFigura(Figura* figura, char* unidad);
void imprimirLienzo(int ancho, int alto, char* unidad);
void imprimirRectangulo(int x, int y, int ancho, int alto, const char* color, char* unidad);
void imprimirCirculo(int cx, int cy, int radio, const char* color, char* unidad);
void imprimirElipse(int cx, int cy, int rx, int ry, const char* color, char* unidad);
void imprimirLinea(int x1, int y1, int x2, int y2, int grosor, const char* color, char* unidad);
void imprimirTexto(int x, int y, int tamano, const char* color, const char* contenido, char* unidad);
void liberarFigura(Figura* figura);

#endif