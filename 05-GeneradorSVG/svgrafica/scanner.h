#ifndef SCANNER_H
#define SCANNER_H

// Tamaño máximo del lexema
#define MAX_LONG_LEXEMA 100

// Enumeración de tipos de tokens
typedef enum {
    TOKEN_FIGURA,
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

static int compararTokens(const void* a, const void* b);
int obtenerLineaActual(void);
static Token leerErrorLexema(void); 
int obtenerColumnaActual(void);
static void leerSiguienteCaracter(void);
Token verSiguienteTokenSinConsumir(void);
static void retroceder(void);
static void ignorarEspacios(void);
static void ignorarComentarios(void);
static Token leerNumero(void);
static Token leerIdentificador(void);
static Token leerLiteralTexto(void);
Token getNextToken(void);
void inicializarScanner(void);
void imprimirToken(Token token);


#endif