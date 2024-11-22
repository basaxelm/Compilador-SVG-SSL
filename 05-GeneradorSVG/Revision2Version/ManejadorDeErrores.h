#ifndef MANEJADOR_DE_ERRORES_H
#define MANEJADOR_DE_ERRORES_H

#include "Scanner.h"
#include "ParserNuevo.h"

extern int indiceErroresSemanticos;

void errorSintactico(const char* mensajeError);
void errorSemantico(const char* mensajeError);
void errorLexico(const char* mensajeError);
void verificarErroresSemanticos();
#endif