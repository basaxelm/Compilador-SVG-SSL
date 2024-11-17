#ifndef ANALIZADOR_SEMANTICO_H
#define ANALIZADOR_SEMANTICO_H

#include "globals.h"


 // Incluir la definición de Nodo y Raiz
#define MAX_CANVAS_WIDTH 1000       //modificar valores si se cree necesario
#define MAX_CANVAS_HEIGHT 1000


// Función principal del análisis semántico
void analizadorSemantico(Nodo *raiz);

// Verificación de límites del lienzo
void verificarLimitesDeLienzo(int coordX, int coordY);

// Verificación de coordenadas dentro del lienzo
void verificarCoordenadas(int x, int y, const char* figura);

// Verificación de figuras específicas
void verificarCirculo(int x, int y, int radio);
void verificarRectangulo(int x, int y, int ancho, int alto);
void verificarElipse(int x, int y, int radioX, int radioY);
void verificarLinea(int x1, int y1, int x2, int y2);

// Función de error para coordenadas fuera de rango
void errorCoordenadasFigura(const char* figura, int figuraNumero);

#endif // ANALIZADOR_SEMANTICO_H
