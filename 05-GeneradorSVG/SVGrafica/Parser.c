#include "Parser.h"
#include "ValoresPorDefecto.h" //HAY MAS PARAMETROS POR DEFAULT AJUSTARLO BIEN MAS TARDE
#include "Semantico.h"
#include "ManejadorDeErrores.h"
#include "Scanner.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//Prototipos
// Prototipos funciones secundarias (mover al parcer3)
static void Match(TipoToken tokenTipo);
static void Lienzo();
static Figura* Figuras();
static Figura* Rectangulo();
static Figura* Circulo();
static Figura* Elipse();
static Figura* Linea();
static Figura* Texto();

// Funciones auxiliares
static const char* obtenerColor(Token token);
//static const char* obtenerLiteralTexto(Token token);

// Variables globales, uso "static" porque solo pueden ser accedidas acá
static Token tokenActual;  
// Dimensiones por defecto
static int lienzoAnchoPorDefecto = TAMANIO_LIENZO_ANCHO_DEFAULT; 
static int lienzoAltoPorDefecto = TAMANIO_LIENZO_ALTO_DEFAULT;
static char * unidadPorDefecto = UNIDAD_DEFAULT;
static char * colorPorDefecto = COLOR_DEFAULT;
static int grosorPorDefecto = GROSOR_DEFAULT;
static int textoTamanioPorDefecto = TAMANO_TEXTO_DEFAULT;


// <unidad-de-traduccion> ::= [opt <lienzo>] <figura>*
Figura* UnidadDeTraduccion(int* lienzoAncho, int* lienzoAlto, char * unidad) { //Estan como punteros xq estan en el main
    inicializarScanner();
    tokenActual = getNextToken();

    if (tokenActual.tipo == TOKEN_PALABRA_CLAVE && strcmp(tokenActual.valor.cadena, "LIENZO") == 0) { //Le agregue que sea == "LIENZO" xq se rompería a futuro si agregamos otra palabra clave. Y en nuestra especificación decimos "...mientras mantiene una estructura modular que facilita futuras expansiones"
        Lienzo();
        verificarDimensionesLienzo(lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);
        tokenActual = getNextToken();
    }

    Figura* listaFiguras = Figuras();

    *lienzoAncho = lienzoAnchoPorDefecto;
    *lienzoAlto = lienzoAltoPorDefecto;
    strcpy(unidad, unidadPorDefecto);

    return listaFiguras;
}

// <lienzo> ::= "LIENZO" <ancho> <alto> <unidad> "."
static void Lienzo() {
    //<ancho>
    Match(TOKEN_CONSTANTE);
    lienzoAnchoPorDefecto = tokenActual.valor.entero;

    //<alto>
    Match(TOKEN_CONSTANTE);
    lienzoAltoPorDefecto = tokenActual.valor.entero;

    //<unidad>
    Match(TOKEN_UNIDAD);
    unidadPorDefecto = tokenActual.valor.cadena;

    //.
    Match(TOKEN_DELIMITADOR);
}

// <figura> ::= <rectangulo> "."| <circulo> "."| <elipse> "."| <linea> "."| <texto> "."
static Figura* Figuras() {
    Figura* primeraFigura = NULL;
    Figura* figuraActual = NULL;

    while (tokenActual.tipo != TOKEN_EOF) {
        Figura* figura = NULL;

        switch(tokenActual.tipo) {
            case TOKEN_FIGURA_RECTANGULO: 
                figura = Rectangulo(); 
            break;
            case TOKEN_FIGURA_CIRCULO: 
                figura = Circulo(); 
            break;
            case TOKEN_FIGURA_ELIPSE: 
                figura = Elipse(); 
            break;
            case TOKEN_FIGURA_LINEA: 
                figura = Linea();
            break;
            case TOKEN_FIGURA_TEXTO: 
                figura = Texto(); 
            break;
            default:
                if(tokenActual.tipo == TOKEN_PALABRA_CLAVE && strcmp(tokenActual.valor.cadena, "LIENZO") == 0) {
                    errorSintactico("No se declaro correctamente el lienzo", tokenActual.linea, tokenActual.columna);
                } else {
                    errorSintactico("Se espera un figura valida", tokenActual.linea, tokenActual.columna);
                }
        }
        Match(TOKEN_DELIMITADOR);

        //Se empieza por armar la cabeza de la lista
        if (primeraFigura == NULL) {
            figuraInicial = figura;
            primeraFigura = figura;
            figuraActual  = figura;
        //El resto
        } else {
            figuraActual->siguiente = figura;
            figuraActual = figura;
        }
        tokenActual = getNextToken();
    }

    return primeraFigura;
}

//<rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> [opt <color>] 
static Figura* Rectangulo() {
    Figura* figura = malloc(sizeof(Figura)); //(Figura*)malloc(sizeof(Figura))
    figura->tipo = RECTANGULO;
    figura->siguiente = NULL;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.rectangulo.x = tokenActual.valor.entero;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.rectangulo.y = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.rectangulo.x, figura->propiedades.rectangulo.y, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);
    
    //<ancho>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.rectangulo.ancho = tokenActual.valor.entero;

    //<alto>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.rectangulo.alto = tokenActual.valor.entero;
    
    analizarDimensionesRectangulo(figura->propiedades.rectangulo.x, figura->propiedades.rectangulo.y, figura->propiedades.rectangulo.ancho, figura->propiedades.rectangulo.alto, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    
    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        tokenActual = getNextToken();
        figura->propiedades.rectangulo.color = obtenerColor(tokenActual);
    } else {
        figura->propiedades.rectangulo.color = colorPorDefecto;
    }

    return figura;
}

//<circulo> ::= "C" <coordenada> <coordenada> <radio> [opt <color>] 
static Figura* Circulo() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = CIRCULO;
    figura->siguiente = NULL;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.circulo.cx = tokenActual.valor.entero;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.circulo.cy = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.circulo.cx, figura->propiedades.circulo.cy, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    //<radio>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.circulo.radio = tokenActual.valor.entero;

    analizarDimensionesCirculo(figura->propiedades.circulo.cx, figura->propiedades.circulo.cy, figura->propiedades.circulo.radio, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        tokenActual = getNextToken();
        figura->propiedades.circulo.color = obtenerColor(tokenActual);
    } else {
        figura->propiedades.circulo.color = colorPorDefecto;
    }

    return figura;
}

//<elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> [opt <color>] 
static Figura* Elipse() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = ELIPSE;
    figura->siguiente = NULL;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.elipse.cx = tokenActual.valor.entero;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.elipse.cy = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.elipse.cx, figura->propiedades.elipse.cy, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    //<radioX>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.elipse.rx = tokenActual.valor.entero;

    //<radioY>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.elipse.ry = tokenActual.valor.entero;

    analizarDimensionesElipse(figura->propiedades.elipse.cx, figura->propiedades.elipse.cy, figura->propiedades.elipse.rx, figura->propiedades.elipse.ry, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        tokenActual = getNextToken();
        figura->propiedades.elipse.color = obtenerColor(tokenActual);
    } else {
        figura->propiedades.elipse.color = colorPorDefecto;
    }

    return figura;
}

//<linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> [opt <grosor>] [opt <color>] 
static Figura* Linea() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = LINEA;
    figura->siguiente = NULL;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.linea.x1 = tokenActual.valor.entero;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.linea.y1 = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.linea.x1, figura->propiedades.linea.y1, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.linea.x2 = tokenActual.valor.entero;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.linea.y2 = tokenActual.valor.entero;

    checkInsideCanvas(figura->propiedades.linea.x2, figura->propiedades.linea.y2, lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    //<grosor>
    tokenActual = verSiguienteTokenSinConsumir(); //IMPORTANTEEE: Esta función espia es util cuando tenemos opciones o mas de un camino en una produccion de la BNF
    if (tokenActual.tipo == TOKEN_CONSTANTE) {
        tokenActual = getNextToken();
        figura->propiedades.linea.grosor = tokenActual.valor.entero;
    } else {
        figura->propiedades.linea.grosor = grosorPorDefecto;
    }

    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        tokenActual = getNextToken();
        figura->propiedades.linea.color = obtenerColor(tokenActual);
    } else {
        figura->propiedades.linea.color = colorPorDefecto;
    }

    return figura;
}

//<texto> ::= "T" <coordenada> <coordenada> [opt <tamaño>] [opt <color>] "\""<contenido>"\"" 
static Figura* Texto() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = TEXTO;
    figura->siguiente = NULL;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.texto.x = tokenActual.valor.entero;

    //<coordenada>
    Match(TOKEN_CONSTANTE);
    figura->propiedades.texto.y = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.texto.x, figura->propiedades.texto.y ,lienzoAnchoPorDefecto, lienzoAltoPorDefecto, tokenActual.linea, tokenActual.columna);

    //<tamaño>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_CONSTANTE) {
        tokenActual = getNextToken(); //Ahora fue visto, regresa
        figura->propiedades.texto.tamanio = tokenActual.valor.entero;
    } else {
        figura->propiedades.texto.tamanio = textoTamanioPorDefecto; // Valor por defecto
    }

    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        tokenActual = getNextToken();
        figura->propiedades.texto.color = obtenerColor(tokenActual);
    } else {
        figura->propiedades.texto.color = colorPorDefecto;
    }

    //<contenido>
    Match(TOKEN_LITERAL_TEXTO);
    figura->propiedades.texto.contenido = tokenActual.valor.cadena;

    return figura;
}

static const char* obtenerColor(Token token) {
    const char *color;

    if (strcmp(token.valor.cadena, "rojo") == 0) {
        color = "red";
    } else if (strcmp(token.valor.cadena, "verde") == 0) {
        color = "green";
    } else if (strcmp(token.valor.cadena, "azul") == 0) {
        color = "blue";
    } else if (strcmp(token.valor.cadena, "amarillo") == 0) {
        color = "yellow";
    } else if (strcmp(token.valor.cadena, "negro") == 0) {
        color = "black";
    } else if (strcmp(token.valor.cadena, "blanco") == 0) {
        color = "white";
    }
    
    return color;
}

static void Match(TipoToken tokenTipo) {
    tokenActual = getNextToken();
 
    if(tokenActual.tipo != tokenTipo) {
        errorSintactico("No coinciden los tipos de token.", tokenActual.linea, tokenActual.columna);
    }
}