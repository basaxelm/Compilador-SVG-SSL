#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Scanner.h"

#define MAX_LENGTH 10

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
    {.entero = 1},
    1,
    1
};

const Token tamanioDefault = { // Token default para tamaño (de texto)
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
    // Cada estructura tiene sus TipoToken requeridos y su posicion es de 0 a n
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,    //0
        TOKEN_CONSTANTE,    //1
        TOKEN_CONSTANTE,    //2
        TOKEN_CONSTANTE,    //3
        TOKEN_COLOR,        //4 -> opcional
        TOKEN_DELIMITADOR   //5
    };

    // El tamaño de la lista de TipoToken sera calculado por el compilador
    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);

        // Si no hay match, o es un atributo default o es un error
        if(siguiente.tipo != requeridos[i]) {
            if(i == 4 && siguiente.tipo == TOKEN_DELIMITADOR) { 
                agregarNodo(arbol, colorDefault); // -> primero agrega el default
                i = 5 ; actual = siguiente; // -> Luego actualiza el contador y el estado de actual
            } else {
                errorSintactico(); // No corresponde el token recibido con el requerido ni tampoco es default
            }
        }
        
        agregarNodo(arbol, actual); // se agrega el nodo al arbol
    }
}

void parsearCirculo(Arbol *arbol) {
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,    //0
        TOKEN_CONSTANTE,    //1
        TOKEN_CONSTANTE,    //2
        TOKEN_COLOR,        //3 -> opcional
        TOKEN_DELIMITADOR   //4
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);

        if(siguiente.tipo != requeridos[i]) {
            if(i == 3 && siguiente.tipo == TOKEN_DELIMITADOR) { 
                agregarNodo(arbol, colorDefault); 
                i = 4 ; actual = siguiente; 
            } else {
                errorSintactico(); 
            }
        }
        
        agregarNodo(arbol, actual); 
    }
}

void parsearLinea(Arbol *arbol) {
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,    //0
        TOKEN_CONSTANTE,    //1
        TOKEN_CONSTANTE,    //2
        TOKEN_CONSTANTE,    //3
        TOKEN_CONSTANTE,    //4 -> opcional
        TOKEN_COLOR,        //5 -> opcional
        TOKEN_DELIMITADOR   //6
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);

        if(siguiente.tipo != requeridos[i]) {
            if(i == 4 && siguiente.tipo == TOKEN_COLOR) { 
                agregarNodo(arbol, grosorDefault); 
                i = 5 ; actual = siguiente; 
            } else if (i == 4 && siguiente.tipo == TOKEN_DELIMITADOR) { 
                agregarNodo(arbol, grosorDefault);
                agregarNodo(arbol, colorDefault);
                i = 6 ; actual = siguiente;
            } else if (i == 5 && siguiente.tipo == TOKEN_DELIMITADOR) { 
                agregarNodo(arbol, colorDefault); 
                i = 6 ; actual = siguiente;
            } else {
                errorSintactico(); 
            }
        }
        
        agregarNodo(arbol, actual); 
    }
}

void parsearTexto(Arbol *arbol) {
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,        //0
        TOKEN_CONSTANTE,        //1
        TOKEN_CONSTANTE,        //2 -> opcional
        TOKEN_COLOR,            //3 -> opcional
        TOKEN_LITERAL_TEXTO,    //4
        TOKEN_DELIMITADOR       //5
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);

        if(siguiente.tipo != requeridos[i]) {
            if(i == 2 && siguiente.tipo == TOKEN_COLOR) { 
                agregarNodo(arbol, tamanioDefault); 
                i = 3; actual = siguiente; 
            } else if (i == 2 && siguiente.tipo == TOKEN_LITERAL_TEXTO) { 
                agregarNodo(arbol, tamanioDefault);
                agregarNodo(arbol, colorDefault);
                i = 4; actual = siguiente;
            } else if (i == 3 && siguiente.tipo == TOKEN_LITERAL_TEXTO) { 
                agregarNodo(arbol, colorDefault); 
                i = 4; actual = siguiente;
            } else {
                errorSintactico(); 
            }
        }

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
} 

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
        Arbol *lienzo = procesarPalabraClave(); 
        arboles[i] = verificarRestricciones(lienzo);
        actual = getNextToken();

        for(i; actual.tipo != TOKEN_EOF; i++) {
        
            switch (actual.tipo)
            { 
            case TOKEN_FIGURA:
                Arbol *arbol = procesarFigura(); // El arbol 
                arboles[i] = verificarRestricciones(arbol);
                actual = getNextToken();
                break;

            default:
                errorSintactico(); // El token recibido no corresponde al comienzo de un constructo
                break;
            }
        }
    }

/* Falta resolver:
    - Arreglo estatico con comportamiento dinamico para aumentar su tamaño: Ver puntero a puntero (**)
    - Valores default para lienzo
    - Reemplazar arbol con raiz
    -
 */
    
}
