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
        errorSintactico();
    }
}


Arbol *procesarPalabraClave(Token token) {
    // Se crea el arbol y se procesan los atributos para cada palabra clave
    Arbol *arbol = crearArbol(token);

    actual = token;

    if(actual.valor.cadena == "LIENZO") {
        /* match(arbol, TOKEN_UNIDAD_MEDIDA) */
        match(arbol, TOKEN_CONSTANTE);
        match(arbol, TOKEN_CONSTANTE);
        match(arbol, TOKEN_DELIMITADOR);
    }
    return arbol;
}

// F principal
void procesarTokens(Token token) {

    for(int i = 0; i++; token.tipo != TOKEN_EOF) {
        
        switch (token.tipo)
        { // Las raices siempre seran palabras claves o figuras
        case TOKEN_PALABRA_CLAVE: 
            arboles[i] = procesarPalabraClave(token);
            break;

        case TOKEN_FIGURA:
            procesarFigura(token);
            break;

        default:
            errorSintactico();
            break;
        }
    }
    
}
