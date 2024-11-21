#ifndef MANEJADOR_DE_ERRORES_H
#define MANEJADOR_DE_ERRORES_H

#include "Scanner.h"
#include "ParserNuevo.h"

void errorSintactico(const char* mensajeError);
void errorSemantico(const char* mensajeError);
#endif