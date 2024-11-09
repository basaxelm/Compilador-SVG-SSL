#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Scanner.h"

#define MAX_LENGTH 25

typedef struct {
    Token token;
    struct Nodo *siguiente;
} Nodo;

typedef struct {
    Nodo *raiz;
} Arbol;

Arbol *arboles[MAX_LENGTH];

static Token actual;
static Token siguiente;


// F auxiliares

    // Cada nodo contiene un token recibido y el siguiente
Nodo *crearNodo(Token token) {
    Nodo *nodo = (Nodo *) malloc(sizeof(Nodo));
    nodo -> token = token;
    nodo -> siguiente = NULL;
    return nodo;
}

    // Cada arbol contiene un primer token recibido que sera la raiz del arbol
    // En nuestro LP, todas las sentencias se representan como arboles simples
Arbol *crearArbol(Token token) {
    Arbol *arbol = (Arbol *) malloc(sizeof(Arbol));
    arbol -> raiz = crearNodo(token);
    return arbol;
}

    // Dado un arbol y un token, lo incorpora al arbol
void agregarNodo(Arbol *arbol, Token token) {
    Nodo *actual = arbol -> raiz;

    while(actual -> siguiente != NULL){
        actual = actual -> siguiente;
    }
    actual -> siguiente = crearNodo(token);
}

    // match maneja los tokens para saber si corresponde el atributo a cada estructura
void match(Arbol *arbol, TipoToken tipoRequerido) {
    siguiente = getNextToken();

    if(siguiente.tipo == tipoRequerido) {
        actual = siguiente;
        agregarNodo(arbol, actual);
    } else {
        errorSintactico(); // No coincide el token requerido con el obtenido 
    }
}


// Estructura de Figuras

void parsearRectanguloElipse(Arbol *arbol) {
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_COLOR);
    match(arbol, TOKEN_DELIMITADOR);
}

void parsearCirculo(Arbol *arbol) {
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_COLOR);
    match(arbol, TOKEN_DELIMITADOR);
}

void parsearLinea(Arbol *arbol) {
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_COLOR);
    match(arbol, TOKEN_DELIMITADOR);
}

void parsearTexto(Arbol *arbol) {
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_CONSTANTE);
    match(arbol, TOKEN_COLOR);
    match(arbol, TOKEN_LITERAL_TEXTO);
    match(arbol, TOKEN_DELIMITADOR);
}


// F de parseo

Arbol *procesarPalabraClave() {
    // Se crea el arbol y se procesan los atributos para cada palabra clave

    Arbol *arbol = crearArbol(actual);

    if(strcmp(actual.valor.cadena, "LIENZO") == 0) {
        /* match(arbol, TOKEN_UNIDAD_MEDIDA) */
        match(arbol, TOKEN_CONSTANTE);
        match(arbol, TOKEN_CONSTANTE);
        match(arbol, TOKEN_DELIMITADOR);
    }
    return arbol;
} // Esta f habilita agregar nuevas palabras claves

Arbol *procesarFigura() {
    // Se crea el arbol y se procesan los atributos para cada figura

    Arbol *arbol = crearArbol(actual);

    char fig = actual.valor.cadena;

    switch (fig)
    {
    case 'R':
        parsearRectanguloElipse(arbol);
        break;

    case 'C':
        parsearCirculo(arbol);
        break;

    case 'E':
        parsearRectanguloElipse(arbol);
        break;

    case 'L':
        parsearLinea(arbol);
        break;

    case 'T':
        parsearTexto(arbol);
        break;    

    default:
        return; 
        break;
    }
    return arbol;
}


// F principal

void procesarTokens() {

    actual = getNextToken();

    // En nuestro LP el primer constructo debe ser el LIENZO
    if(actual.tipo == TOKEN_PALABRA_CLAVE) { 

        if(strcmp(actual.valor.cadena, "LIENZO") == 0) {
            
            // Las raices siempre seran palabras claves o figuras
            int i = 0;
            arboles[i] = procesarPalabraClave();
            actual = getNextToken();

            for(i ; i++; actual.tipo != TOKEN_EOF) {
            
                switch (actual.tipo)
                { 
                case TOKEN_FIGURA:
                    arboles[i] = procesarFigura();
                    actual = getNextToken();
                    break;

                default:
                    errorSintactico(); // El token recibido no corresponde al comienzo de un constructo
                    break;
                }
            }
        } else {
            errorSintactico(); // La primera sentencia debe ser un lienzo
        }
    }

/* Falta resolver:
    - Arreglo estatico con comportamiento dinamico para aumentar su tamaño
    - Resolver el token faltante para LIENZO
    - Coordinar con Scanner y generador de codigo
 */
    
}
