#include "Scanner.h"
#include "ManejadorDeErrores.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Tabla de tokens reservados
typedef struct {
    const char* lexema;
    TipoToken tipo;
} TablaTokens;

// Tabla de tokens para bsearch (ordenada alfabeticamente)
static const TablaTokens tablaTokens[] = {
    {"C", TOKEN_FIGURA_CIRCULO},
    {"E", TOKEN_FIGURA_ELIPSE},
    {"L", TOKEN_FIGURA_LINEA},
    {"LIENZO", TOKEN_PALABRA_CLAVE}, // Como en la visión mencionamos que nos orientaremos a que todo este en español, cambio de VIEWPORT -> LIENZO (Revisar especificación)
    {"R", TOKEN_FIGURA_RECTANGULO},
    {"T", TOKEN_FIGURA_TEXTO},
    {"amarillo", TOKEN_COLOR},
    {"azul", TOKEN_COLOR},
    {"blanco", TOKEN_COLOR},
    {"cm", TOKEN_UNIDAD},
    {"in", TOKEN_UNIDAD},
    {"negro", TOKEN_COLOR},
    {"porc", TOKEN_UNIDAD},
    {"px", TOKEN_UNIDAD},
    {"rojo", TOKEN_COLOR},
    {"verde", TOKEN_COLOR}
};

//Prototipos
static int compararTokens(const void* a, const void* b);
static void leerSiguienteCaracter(void);
//static int obtenerLineaActual(void);
static Token leerErrorLexema(void); 
//static int obtenerColumnaActual(void);
//void retroceder(void);
static void ignorarEspacios(void);
static void ignorarComentarios(void);
static Token leerNumero(void);
//Token leerIdentificador(void);
static Token leerLiteralTexto(void);
//static void imprimirToken(Token token);

//funciones para el lexema dinamico
static void verificarCapacidadLexema(char** p);
static void reiniciarLexema(void);

// Variables para la linea y columna actuales
static char caracterActual;
static int lineaActual = 1;
static int columnaActual = 0;

// Variable estática para almacenar el último token espiado
static Token tokenVistaPrevia;
static int fueEspiado = 0;

// Buffer para lexemas
//static char lexema[MAX_LONG_LEXEMA];

static char* lexema = NULL;
static int capacidad_lexema = MAX_LONG_LEXEMA;



// Función de comparación para bsearch
// La función bsearch es una función genérica que no sabe previamente el tipo de datos en el arreglo que va a buscar. 
// Necesita que la función de comparación (compararTokens) acepte punteros genéricos (void*), así ta diseñado
static int compararTokens(const void* a, const void* b) {
    const char* clave = (const char*)a; //Clave
    const TablaTokens* token = (const TablaTokens*)b; //Valor
    return strcmp(clave, token->lexema);
}

// Funciones para obtener la linea y columna actual
/*int obtenerLineaActual(void) {
    return lineaActual;
}

int obtenerColumnaActual(void) {
    return columnaActual;
}*/

// Función para leerSiguienteCaracter, y no tener puro getchar
static void leerSiguienteCaracter(void) {
    caracterActual = getchar();
    if (caracterActual == '\n') {
        lineaActual++;
        columnaActual = 0;
    } else {
        columnaActual++;
    }
}


// Función para ver el siguiente token sin consumirlo (Lo vimos varias veces en clase, creo q servirá para el parser, nose)
Token verSiguienteTokenSinConsumir(void) {
    if (!fueEspiado) {
        tokenVistaPrevia = getNextToken();
        fueEspiado = 1;
    }
    return tokenVistaPrevia;
}

// Función para retroceder un carácter. PD: quizas sirva para el parser.
/*static void retroceder(void) {
    ungetc(caracterActual, stdin);
    columnaActual--;
}*/

// Función para ignorar espacios en blanco
static void ignorarEspacios(void) {
    while (isspace(caracterActual)) {
        leerSiguienteCaracter();
    }
}

// Función para ignorar comentarios
static void ignorarComentarios(void) {
    if (caracterActual == '#') {
        leerSiguienteCaracter();
        if (caracterActual == '#') { // Comentario multilinea
            leerSiguienteCaracter();
            while (1) {
                if (caracterActual == EOF) //Si es solo ##, tiene q cortar de igual forma
                    return;
                if (caracterActual == '#') {
                    leerSiguienteCaracter();
                    if (caracterActual == '#') {
                        leerSiguienteCaracter();
                        return; //Si detecta los ## finales termina el comentario multilinea
                    }
                }
                leerSiguienteCaracter(); //Lee el siguiente carácter y lo ignora xq es un comentario
            }
        } else { // Comentario de una linea
            while (caracterActual != '\n' && caracterActual != EOF) {
                leerSiguienteCaracter();
            }
        }
    }
}

// Función para leer un número
static Token leerNumero(void) {
    Token token;
    // Inicializar el lexema con la capacidad inicial
    lexema = malloc(capacidad_lexema);
    char* p = lexema; // Con el puntero es más fácil recorrer el char y para no perder la referencia al comienzo de lexema
    
    token.linea = lineaActual;
    token.columna = columnaActual;

    while (isdigit(caracterActual)) {
        verificarCapacidadLexema(&p);
        *p++ = caracterActual;
        leerSiguienteCaracter();
    }
    
    // Agregué estas condiciones porque si el token es 42fbi, no sería válido.
    // Verifica si el siguiente carácter es válido para terminar un número
    if (isspace(caracterActual) || caracterActual == '.' || caracterActual == EOF || caracterActual == '#') { //Esto abre la posibilidad de que el delimitador no dependa de un espacio --> R 10 20 30 40. == R 10 20 30 40 .
        *p = '\0'; //Esto lo vimos en clase el dia 15/10, es más performante
        token.tipo = TOKEN_CONSTANTE;
        token.valor.entero = atoi(lexema);
        
    } else {
        // Si no es un delimitador válido, seguir leyendo el lexema inválido
        while (!isspace(caracterActual) && caracterActual != '.' && caracterActual != EOF && caracterActual != '#') {
            verificarCapacidadLexema(&p);
            *p++ = caracterActual;
            leerSiguienteCaracter();
        }
        *p = '\0';
        
        token.tipo = TOKEN_ERROR;
        token.valor.cadena = strdup(lexema); //Crea una copia de una cadena, en una nueva ubicación de memoria (q hay q liberar). Necesitamos una copia porque 'lexema' se va a reiniciar. Lo hice xq no me siento comodo con malloc/calloc. Si quieren lo cambiamos o le preguntamos al profe.
        token.linea = lineaActual;
        token.columna = columnaActual;
    }
    
    reiniciarLexema();
    return token;
}

// Función para leer un identificador o palabra reservada. Palabra reservada es un subconjunto de identificadores, por lo q no tiene sentido separarlos.
// Lee la tablaTokens y devuelve el tipo
// Si decidimos incluir la funcionalidad "REFERENCIADO @identificador", nos puede servir
//static Token leerIdentificador(void) {
static Token leerTokenDeTabla(void) {
    Token token;
    lexema = malloc(capacidad_lexema);
    char* p = lexema;
    
    token.linea = lineaActual;
    token.columna = columnaActual;

    while (isalpha(caracterActual) || caracterActual == '_' || isdigit(caracterActual)) { // Solo letras porque quitamos el identificador que existia para la funcionalidad "referencia - @identificador"
        verificarCapacidadLexema(&p);
        *p++ = caracterActual;
        leerSiguienteCaracter();
    }
    *p = '\0';
    
    // Buscar en la tabla de tokens usando bsearch
    TablaTokens* encontrado = bsearch(lexema, tablaTokens, sizeof(tablaTokens) / sizeof(TablaTokens), sizeof(TablaTokens), compararTokens);
    
    if (encontrado) {
        token.tipo = encontrado->tipo;
    } else { //Significa q el puntero es null y no lo encontró en la tabla
        token.tipo = TOKEN_ERROR;
    }
    
    token.valor.cadena = strdup(lexema); //No estoy seguro si el valor de una palabra reservada es un string. Creo q el profe habia mencionado q el valor era un valor representativo o que era el nombre de la variable en sí, nose
    
    reiniciarLexema();
    return token;
}

// Función para leer un literal de texto
static Token leerLiteralTexto(void) {
    Token token;
    lexema = malloc(capacidad_lexema);
    char* p = lexema;
    
    leerSiguienteCaracter(); // Saltar comilla inicial
    while (caracterActual != '"' && caracterActual != EOF) {
        verificarCapacidadLexema(&p);
        *p++ = caracterActual;
        leerSiguienteCaracter();
    }
    *p = '\0';
    
    if (caracterActual == '"') {
        leerSiguienteCaracter();
        token.tipo = TOKEN_LITERAL_TEXTO;
        token.valor.cadena = strdup(lexema);
    } else {
        token.tipo = TOKEN_ERROR;
        token.valor.cadena = NULL;
    }

    token.linea = lineaActual;
    token.columna = columnaActual;
    
    reiniciarLexema();
    return token;
}
// Función para leer un lexema inválido completo
// Esto lo surgió debido a que si tenemos $$azul, me retornaría TOKEN_ERROR, TOKEN_ERROR, TOKEN_COLOR. Pero todo el lexema es un error y no tiene q tratarse de manera independiente
static Token leerErrorLexema(void) {
    Token token;
    lexema = malloc(capacidad_lexema);
    char* p = lexema;

    token.linea = lineaActual;
    token.columna = columnaActual;

    // Comenzamos a capturar el lexema inválido
    while (!isspace(caracterActual) && caracterActual != '.' && caracterActual != '#' && 
           caracterActual != '"' && caracterActual != EOF) {
        verificarCapacidadLexema(&p);
        *p++ = caracterActual;
        leerSiguienteCaracter();
    }

    *p = '\0'; // Terminar la cadena

    token.tipo = TOKEN_ERROR;
    token.valor.cadena = strdup(lexema); // Almacenar el lexema inválido

    reiniciarLexema();
    return token;
}

// Función principal del scanner
Token getNextToken(void) {
    Token token;

    // Verifica si se vió el proximo token sin consumirlo (espiarlo). Si fue así todo ya lo tenemos en tokenVistaPrevia y si necesitamos obtener el siguiente token (getNextToken), reutilizamos esto y evitamos pasar por todo
    if (fueEspiado) {
        token = tokenVistaPrevia;
        fueEspiado = 0;
        return token;
    }
    
    while (1) {
        ignorarEspacios();
        
        if (caracterActual == '"') {
            return leerLiteralTexto();
        }
        
        if (caracterActual == '#') {
            ignorarComentarios();
            continue;
        }
        
        if (caracterActual == EOF) {
            token.tipo = TOKEN_EOF;
            token.linea = lineaActual;
            token.columna = columnaActual;

            return token;
        }
        
        if (isdigit(caracterActual)) {
            return leerNumero();
        }
        
        if (isalpha(caracterActual)) {
            return leerTokenDeTabla();
        }
        
        if (caracterActual == '.') {
            token.tipo = TOKEN_DELIMITADOR;
            token.linea = lineaActual;
            token.columna = columnaActual;
            leerSiguienteCaracter();
            return token;
        }
        
         // Carácter no reconocido: manejar como lexema inválido
        token = leerErrorLexema();
        errorLexico("Caracter ingresado no valido", token.linea, token.columna);
        return token;
    }
}

// Función para inicializar el scanner desde stdin
void inicializarScanner(void) {
    lineaActual = 1;
    columnaActual = 0;
    fueEspiado = 0;
    //lexema = malloc(capacidad_lexema);
    leerSiguienteCaracter();
}


//Manejo lexema dinamico
void verificarCapacidadLexema(char** p) {
    if (*p - lexema >= capacidad_lexema - 1) {  //se verifica previo a desbordar el buffer
        capacidad_lexema += 50;
        lexema = realloc(lexema, capacidad_lexema);
        *p = lexema + (*p - lexema);
    }
}

void reiniciarLexema() {
    free(lexema);
    lexema = NULL;
    capacidad_lexema = 100;
    //lexema = malloc(capacidad_lexema);
}

// Función auxiliar para imprimir tokens
/*void imprimirToken(Token token) {
    printf("Token en linea %d, columna %d: ", token.linea, token.columna);

    switch(token.tipo) {
        case TOKEN_FIGURA:
            printf("FIGURA: %s\n", token.valor.cadena);
            break;
        case TOKEN_CONSTANTE:
            printf("CONSTANTE: %d\n", token.valor.entero);
            break;
        case TOKEN_COLOR:
            printf("COLOR: %s\n", token.valor.cadena);
            break;
        case TOKEN_DELIMITADOR:
            printf("DELIMITADOR: .\n");
            break;
        case TOKEN_PALABRA_CLAVE:
            printf("PALABRA CLAVE: LIENZO\n");
            break;
        case TOKEN_LITERAL_TEXTO:
            printf("LITERAL TEXTO: %s\n", token.valor.cadena);
            break;
        case TOKEN_EOF:
            printf("EOF\n");
            break;
        case TOKEN_ERROR:
            printf("ERROR\n");
            break;
        case TOKEN_UNIDAD:
            printf("UNIDAD: %s\n", token.valor.cadena);
            break;
        default:
            printf("TOKEN DESCONOCIDO\n");
    }
}*/
// NOTA: Hay q borrar el main, el scanner no es el archivo principal, es un módulo aparte
/*int main(void) { 
    inicializarScanner();

    // Leer tokens hasta encontrar EOF
    Token token;
    do {
        token = getNextToken();
        imprimirToken(token);
        
        // Liberar memoria si el token tiene un string
        if ((token.tipo == TOKEN_FIGURA || 
             token.tipo == TOKEN_COLOR || 
             token.tipo == TOKEN_LITERAL_TEXTO) && 
             token.valor.cadena != NULL) {
            free(token.valor.cadena);
        }
    } while (token.tipo != TOKEN_EOF);

    return 0;
}*/









