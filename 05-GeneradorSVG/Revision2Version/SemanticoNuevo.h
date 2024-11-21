#ifndef ANALIZADOR_SEMANTICO_H
#define ANALIZADOR_SEMANTICO_H

#include "ManejadorDeErrores.h"

#define TAMANIO_LIENZO_ANCHO_MAX 1000
#define TAMANIO_LIENZO_ALTO_MAX 1000

extern int lienzoAnchoMaxAdmisible;
extern int lienzoAltoMaxAdmisible;

void verificarDimensionesLienzo(int x, int y);
void checkInsideCanvas(int x, int y, int anchoLienzo, int altoLienzo);
void analizarDimensionesRectangulo(int x, int y, int ancho, int alto, int anchoLienzo, int altoLienzo);
void analizarDimensionesCirculo(int cx, int cy, int radio, int anchoLienzo, int altoLienzo);
void analizarDimensionesElipse(int cx, int cy, int rx, int ry, int anchoLienzo, int altoLienzo);
void analizarDimensionesLinea(int x2, int y2, int anchoLienzo, int altoLienzo);

#endif