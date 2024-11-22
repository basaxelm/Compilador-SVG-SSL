#ifndef SCANNER_H
#define SCANNER_H

#include "ManejadorDeErrores.h"
// Tamaño máximo del lexema
#define MAX_LONG_LEXEMA 100

// Enumeración de tipos de tokens
typedef enum {
    TOKEN_FIGURA_CIRCULO,
    TOKEN_FIGURA_ELIPSE,
    TOKEN_FIGURA_LINEA,
    TOKEN_FIGURA_RECTANGULO,
    TOKEN_FIGURA_TEXTO,
    TOKEN_CONSTANTE,
    TOKEN_COLOR,
    TOKEN_DELIMITADOR,
    TOKEN_PALABRA_CLAVE,
    TOKEN_LITERAL_TEXTO,
    TOKEN_EOF, //El profe mencionó que hay que distinguir de un token erroneo del EOF
    TOKEN_ERROR, //El profe mencionó q tiene q estar
    TOKEN_UNIDAD
} TipoToken;

// Unión para almacenar el valor del token
typedef union {
    int entero;
    char* cadena;
} ValorToken;

// Estructura del token
typedef struct {
    TipoToken tipo;
    ValorToken valor;
    int linea;
    int columna;
} Token;

Token verSiguienteTokenSinConsumir(void);
Token getNextToken(void);
void inicializarScanner(void);


#endif