#ifndef MANEJADOR_DE_ERRORES_H
#define MANEJADOR_DE_ERRORES_H

#include "Figura.h"

extern Figura* figuraInicial;

void errorSintactico(const char* mensajeError, int linea, int columna);
void errorSemantico(const char* mensajeError, int linea, int columna);
void errorSemanticoLienzo(const char* mensajeError, int linea, int columna);
void errorLexico(const char* mensajeError, int linea, int columna);
void verificarErroresSemanticos();
void liberarFigura(Figura* figura);
#endif