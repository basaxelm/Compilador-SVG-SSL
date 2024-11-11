#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Scanner.h"

#define MAX_LENGTH 25
#define INITIAL_CAPACITY 10

typedef struct {
    ValorToken valor;
    struct Nodo *siguiente;
} Nodo;

/*
typedef struct {
    Nodo *raiz;
} Arbol;
*/
//Arbol *arboles[MAX_LENGTH];



typedef Nodo* Raiz;
//Datos necesarios para ela estructura dinamica
Nodo **arboles;        // ** de esta forma puedo trabajar con arrays dinamicos, mi lista debe ser de puntero(NodoRaiz)
int capacidad = INITIAL_CAPACITY;  
int tamano = 0;

char* unidadDeMedida;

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
/*
Arbol *crearArbol(Token token) {
    Arbol *arbol = (Arbol *) malloc(sizeof(Arbol));
    arbol -> raiz = crearNodo(token);
    return arbol;
}
*/

//primero obtenemos el token y creamos la raiz que ira al array
//ejemplo de uso :   >> Raiz figura = crearRaiz(Token token)
Raiz crearRaizParaFifura(Token token){
    Raiz raiz = (Raiz) malloc(sizeof(Nodo));
    if (raiz == NULL) {
        fprintf(stderr, "Error al asignar memoria para la raíz\n");
        exit(1);  // Obien desarrollar una funcion del manejador de errores
    }
    raiz -> valor = token.valor;
    raiz -> siguiente = NULL;
}
//creada la raiz agregamos la figura o raiz al array
//agregarRaiz()
void agregarRaiz(Nodo **arboles, int *capacidad, int *tamano, Raiz raiz) {
    // Verificar si hay espacio suficiente en el arreglo de punteros
    if (*tamano >= *capacidad) {
        // Si no hay espacio, aumentar la capacidad en 10
        *capacidad += 10;

        // Redimensionar el arreglo de punteros para almacenar más nodos
        *arboles = (Nodo**)realloc(*arboles, *capacidad * sizeof(Nodo*));

        // Verificar si realloc falló
        if (*arboles == NULL) {
            //VER COMO MANEJAR EL ERROR           <<<<<---------------------===============
        }
    }
    (arboles)[*tamano] = raiz;
    // Incrementar el tamaño del arreglo (cantidad de punteros almacenados)
    (*tamano)++;
}



    // Dado un arbol y un token, lo incorpora al arbol
/*
void agregarNodo(Arbol *arbol, Token token) {
    Nodo *actual = arbol -> raiz;

    while(actual -> siguiente != NULL){
        actual = actual -> siguiente;
    }
    actual -> siguiente = crearNodo(token);
}
*/
void agregarNodo(Raiz raiz, Token token) {
    Nodo *actual = raiz;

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

void parsearRectanguloElipse(Raiz raiz) {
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
            agregarNodo(raiz, colorDefault); // -> primero agrega el default
            actual = siguiente; // -> Luego actualiza el estado de actual
        } else {
            errorSintactico();
        }

        agregarNodo(raiz, actual);
    }
}

void parsearCirculo(Raiz raiz) {
    const TipoToken requeridos[] = {
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_CONSTANTE,
        TOKEN_COLOR,
        TOKEN_DELIMITADOR
    };

    for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
        match(requeridos[i]);
        agregarNodo(raiz, actual);
    }
}

void parsearLinea(Raiz raiz) {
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
        agregarNodo(raiz, actual);
    }
}

void parsearTexto(Raiz raiz) {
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
        agregarNodo(raiz, actual);
    }
}


// F de parseo

Raiz procesarPalabraClave() {
    // Se crea el arbol y se procesan los atributos para cada palabra clave

    Raiz raiz = crearNodo(actual);

    if(strcmp(actual.valor.cadena, "LIENZO") == 0) {
        const TipoToken requeridos[] = {
            TOKEN_UNIDAD,
            TOKEN_CONSTANTE,
            TOKEN_CONSTANTE,
            TOKEN_DELIMITADOR
        };

        for(int i = 0; i < sizeof(requeridos) / sizeof(TipoToken); i++) {
            match(requeridos[i]);
            agregarNodo(raiz, actual);
        }
    }
    return raiz;
} // Esta f habilita agregar nuevas palabras claves

Raiz procesarFigura() {
    // Se crea el arbol y se procesan los atributos para cada figura

    Raiz raiz = crearArbol(actual);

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

    arboles = malloc(capacidad * sizeof(Nodo*));    //asigno memoria para el array, con la capacidad indicada

    match(TOKEN_PALABRA_CLAVE); // En nuestro LP, el primer token DEBE ser la palabra clave LIENZO
    
    //podria no ser el primer token el lienzo?? en ese caso se tomaria el defecto???
    if(strcmp(actual.valor.cadena, "LIENZO") == 0) {
            
        // Las raices siempre seran palabras claves o figuras
        int i = 0;
        Raiz raizDeFigura = procesarPalabraClave();
        agregarRaiz(arboles, capacidad, tamano, raizDeFigura);    //AGREGO RAIZ AL ARRAY
        actual = getNextToken();
        

        for(i; i++; actual.tipo != TOKEN_EOF) {     //creo que seria i=1
        
            switch (actual.tipo)
            { 
            case TOKEN_FIGURA:
                Raiz raizDeFigura = procesarFigura();
                agregarRaiz(arboles, capacidad, tamano, raizDeFigura);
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
