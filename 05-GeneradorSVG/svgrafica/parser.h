#ifndef PARSER_H
#define PARSER_H

//#include "scanner.h" // Para los tipos de Token y funciones de escaneo (lo incluyo en el globals)
#include "globals.h" // Para acceder a las variables y funciones globales

static Token actual;
static Token siguiente;

//Verificar si omiti alguna

// Funciones de manejo de árboles
Nodo *crearArbol(Token token);
Nodo *crearNodo(Token token);
void agregarNodo(Nodo *raiz, Token token);
void agregarRaiz(Nodo **arboles, Nodo *raiz);

// Funciones de parseo de figuras
void parsearRectanguloElipse(Nodo *raiz);
void parsearCirculo(Nodo *raiz);
void parsearLinea(Nodo *raiz);
void parsearTexto(Nodo *raiz);

// Funciones de procesamiento de estructuras
Nodo *agregarLienzoDefault();
Nodo *procesarPalabraClave();
Nodo *procesarFigura();

// Funcion principal de procesamiento de tokens
void procesarTokens();

// Constantes de tokens por defecto
extern const Token colorDefault;
extern const Token grosorDefault;
extern const Token tamanioDefault;
extern const Token lienzoDefault;
extern const Token anchoAltoDefault;
extern const Token unidadDefault;
extern const Token delimitador;

// Definir las funciones usadas para errores sintactico enviadas al manejador de errores


#endif // PARSER_H
