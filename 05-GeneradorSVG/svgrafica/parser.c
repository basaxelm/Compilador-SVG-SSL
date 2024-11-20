#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include "scanner.h"
#include "parser.h"

#define INITIAL_CAPACITY 10

/* Estructuras a utilizar para el parser y el arbol 
 
    // Nodos y tokens
typedef struct {
    ValorToken valor;
    struct Nodo *siguiente;
} Nodo;

Nodo **arboles;
int capacidad = INITIAL_CAPACITY;
int cantidad = 0;

char* unidadDeMedida;

static Token actual;
static Token siguiente;
*/
    // Atributos default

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

    // Lienzo default

const Token lienzoDefault = { // Token default para tamaño (de texto)
    TOKEN_PALABRA_CLAVE,
    {.cadena = "LIENZO"},
    1,
    1
};

const Token anchoAltoDefault = { // Token default para tamaño (de texto)
    TOKEN_CONSTANTE,
    {.entero = 500},
    1,
    1
};

const Token unidadDefault = { // Token default para tamaño (de texto)
    TOKEN_UNIDAD,
    {.cadena = "px"},
    1,
    1
};

const Token delimitador = { // Token default para tamaño (de texto)
    TOKEN_DELIMITADOR,
    {.cadena = "."},
    1,
    1
};

/* F auxiliares */

    // A partir de una raiz, se crea el arbol simple para la figura
Nodo *crearArbol(Token token) {
    Nodo *raiz = (Nodo *) malloc(sizeof(Nodo));
    raiz -> valor = token.valor;
    raiz -> siguiente = NULL;
    return raiz;
}

    // Permite crear un nodo a partir de un token
Nodo *crearNodo(Token token) {
    Nodo *nodo = (Nodo *) malloc(sizeof(Nodo));
    nodo -> valor = token.valor;
    nodo -> siguiente = NULL;
    return nodo;
}

    // Dado un arbol y un token, lo incorpora al arbol
void agregarNodo(Nodo *raiz, Token token) {
    Nodo *actual = raiz -> siguiente;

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

    // Esta f permite que el array de arboles tenga un comportamiento dinamico
void agregarRaiz(Nodo **arboles, Nodo *raiz) {

    if(cantidad >= capacidad) { 
        capacidad += 10;

        *arboles = (Nodo **) realloc(*arboles, capacidad * sizeof(Nodo));

        // agregar verificacion de error si realloc devuelve NULL
    }

    (arboles)[cantidad] = raiz;
    cantidad++;
}

/* Estructura de Figuras */

void parsearRectanguloElipse(Nodo *raiz) {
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
                agregarNodo(raiz, colorDefault); // -> primero agrega el default
                i += 1 ; actual = siguiente; // -> Luego actualiza el contador y el estado de actual
            } else {
                errorSintactico(); // No corresponde el token recibido con el requerido ni tampoco es default
            }
        }
        
        agregarNodo(raiz, actual); // se agrega el nodo al arbol
    }
}

void parsearCirculo(Nodo *raiz) {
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
                agregarNodo(raiz, colorDefault); 
                i += 1 ; actual = siguiente; 
            } else {
                errorSintactico(); 
            }
        }
        
        agregarNodo(raiz, actual); 
    }
}

void parsearLinea(Nodo *raiz) {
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
                agregarNodo(raiz, grosorDefault); 
                i += 1 ; actual = siguiente; 
            } else if (i == 4 && siguiente.tipo == TOKEN_DELIMITADOR) { 
                agregarNodo(raiz, grosorDefault);
                agregarNodo(raiz, colorDefault);
                i += 2 ; actual = siguiente;
            } else if (i == 5 && siguiente.tipo == TOKEN_DELIMITADOR) { 
                agregarNodo(raiz, colorDefault); 
                i += 1 ; actual = siguiente;
            } else {
                errorSintactico(); 
            }
        }
        
        agregarNodo(raiz, actual); 
    }
}

void parsearTexto(Nodo *raiz) {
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
                agregarNodo(raiz, tamanioDefault); 
                i += 1; actual = siguiente; 
            } else if (i == 2 && siguiente.tipo == TOKEN_LITERAL_TEXTO) { 
                agregarNodo(raiz, tamanioDefault);
                agregarNodo(raiz, colorDefault);
                i += 2; actual = siguiente;
            } else if (i == 3 && siguiente.tipo == TOKEN_LITERAL_TEXTO) { 
                agregarNodo(raiz, colorDefault); 
                i += 1; actual = siguiente;
            } else {
                errorSintactico(); 
            }
        }

        agregarNodo(raiz, actual);
    }
}


// F de parseo

Nodo *agregarLienzoDefault() {
    Nodo *raiz = crearArbol(lienzoDefault);
    agregarNodo(raiz, unidadDefault);
    agregarNodo(raiz, anchoAltoDefault);
    agregarNodo(raiz, anchoAltoDefault);
    agregarNodo(raiz, delimitador);
    return raiz;
}

Nodo *procesarPalabraClave() {
    // Se crea el arbol y se procesan los atributos para cada palabra clave

    Nodo *raiz = crearArbol(actual);

    const TipoToken requeridos[] = {
        TOKEN_UNIDAD,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_DELIMITADOR
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);

        if(siguiente.tipo != requeridos[i]) errorSintactico();

        agregarNodo(raiz, actual);
    }
    return raiz;
} 

Nodo *procesarFigura() {
    // Se crea el arbol y se procesan los atributos para cada figura

    Nodo *raiz = crearArbol(actual);

    char fig = actual.valor.cadena;

    switch (fig)
    {
    case 'R':
        parsearRectanguloElipse(raiz);
        break;

    case 'C':
        parsearCirculo(raiz);
        break;

    case 'E':
        parsearRectanguloElipse(raiz);
        break;

    case 'L':
        parsearLinea(raiz);
        break;

    case 'T':
        parsearTexto(raiz);
        break;    

    default:
        return; 
        break;
    }
    return raiz;
}


// F principal

void procesarTokens() {
    // En nuestro LP, el primer token DEBE ser la palabra clave LIENZO
    match(TOKEN_PALABRA_CLAVE);         

    // Esta garantizado que siguiente esta inicializado en este punto
    if(siguiente.tipo == TOKEN_PALABRA_CLAVE) {
        Nodo *raiz = procesarPalabraClave(); 
        agregarRaiz(arboles, verificarRestricciones(raiz));
        actual = getNextToken();

    } else {
        Nodo *raiz = agregarLienzoDefault();
        agregarRaiz(arboles, raiz);
        actual = siguiente;

    }

    for(cantidad; actual.tipo != TOKEN_EOF; cantidad++) {
        
        switch (actual.tipo)
        { 
        case TOKEN_FIGURA:
            Nodo *raiz = procesarFigura();  
            agregarRaiz(arboles, verificarRestricciones(raiz));
            actual = getNextToken();
            break;

        default:
            errorSintactico(); // El token recibido no corresponde al comienzo de un constructo
            break;
        }
    }
}
