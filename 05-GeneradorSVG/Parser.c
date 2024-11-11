#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Scanner.h"

#define MAX_LENGTH 25

typedef struct {
    ValorToken valor;
    struct Nodo *siguiente;
} Nodo;

typedef struct {
    Nodo *raiz;
} Arbol;

Arbol *arboles[MAX_LENGTH];

static Token actual;
static Token siguiente;

const Token colorDefault = { // Token default para color
    TOKEN_COLOR,
    {.cadena = "negro"},
    1,
    1
};

const Token grosorDefault = { // Token default para grosor (de linea)
    TOKEN_CONSTANTE,
    {.entero = 5},
    1,
    1
};

const Token tamañoDefault = { // Token default para tamaño (de texto)
    TOKEN_COLOR,
    {.entero = 20},
    1,
    1
};


// F auxiliares

    // Cada nodo contiene el valor del token recibido
Nodo *crearNodo(Token token) {
    Nodo *nodo = (Nodo *) malloc(sizeof(Nodo));
    nodo -> valor = token.valor;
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


    // match recibe un TipoToken como argumento y verifica que sea igual al del siguiente token 
void match(TipoToken tipoRequerido) {
    siguiente = getNextToken();

    if(siguiente.tipo == tipoRequerido) {
        actual = siguiente;
    } else {
        return; // puede que el requerido sea un TipoToken default o un error sintactico
    }
}


// Estructura de Figuras

void parsearRectanguloElipse(Arbol *arbol) {
    // Cada estructura tiene sus TipoToken requeridos
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_COLOR,
        TOKEN_DELIMITADOR
    };
    // El tamaño de la lista de TipoToken sera calculado por el compilador
    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);

        if(requeridos[i] == TOKEN_COLOR && siguiente.tipo == TOKEN_DELIMITADOR) {
            agregarNodo(arbol, colorDefault); // -> primero agrega el default
            actual = siguiente; // -> Luego actualiza el estado de actual
        } else {
            errorSintactico();
        }

        agregarNodo(arbol, actual);
    }
}

void parsearCirculo(Arbol *arbol) {
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_COLOR,
        TOKEN_DELIMITADOR
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);
        agregarNodo(arbol, actual);
    }
}

void parsearLinea(Arbol *arbol) {
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_COLOR,
        TOKEN_DELIMITADOR
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);
        agregarNodo(arbol, actual);
    }
}

void parsearTexto(Arbol *arbol) {
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_COLOR,
        TOKEN_LITERAL_TEXTO,
        TOKEN_DELIMITADOR
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);
        agregarNodo(arbol, actual);
    }
}


// F de parseo

Arbol *procesarPalabraClave() {
    // Se crea el arbol y se procesan los atributos para cada palabra clave

    Arbol *arbol = crearArbol(actual);

    if(strcmp(actual.valor.cadena, "LIENZO") == 0) {
        const TipoToken requeridos[] = {
            TOKEN_UNIDAD,
            TOKEN_CONSTANTE,
            TOKEN_CONSTANTE,
            TOKEN_DELIMITADOR
        };

        for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
            match(requeridos[i]);
            agregarNodo(arbol, actual);
        }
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

    match(TOKEN_PALABRA_CLAVE); // En nuestro LP, el primer token DEBE ser la palabra clave LIENZO
    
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
    }

/* Falta resolver:
    - Arreglo estatico con comportamiento dinamico para aumentar su tamaño
    - Resolver el token faltante para LIENZO
    - Coordinar con Scanner y generador de codigo
 */
    
}
