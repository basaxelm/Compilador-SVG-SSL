#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ParserNuevo.h"
#include "Scanner.h"
#include "Figura.h"
#include "ValoresPorDefecto.h" //HAY MAS PARAMETROS POR DEFAULT AJUSTARLO BIEN MAS TARDE
#include "SemanticoNuevo.h"


//Prototipos
// Prototipos funciones secundarias (mover al parcer3)
static void Match(TipoToken tokenTipo);
static void Lienzo();
static Figura* Figuras();
static Figura* FiguraElemento();
static Figura* Rectangulo();
static Figura* Circulo();
static Figura* Elipse();
static Figura* Linea();
static Figura* Texto();

// Funciones auxiliares
static const char* obtenerColor(Token token);
static const char* obtenerLiteralTexto(Token token);

// Variables globales, uso "static" porque solo pueden ser accedidas acá
extern Token tokenActual;
static int lienzoAnchoPorDefecto = TAMANIO_LIENZO_ANCHO_DEFAULT; // Dimensiones por defecto
static int lienzoAltoPorDefecto = TAMANIO_LIENZO_ALTO_DEFAULT;
static char * unidadPorDefecto = UNIDAD_DEFAULT;


Token tokenActual;
// <unidad-de-traduccion> ::= [opt <lienzo>] <figura>*
Figura* UnidadDeTraduccion(int* lienzoAncho, int* lienzoAlto, char * unidad) { //Estan como punteros xq estan en el main
    inicializarScanner();
    tokenActual = getNextToken();

    if (tokenActual.tipo == TOKEN_ERROR) {
        printf("Error lexico pa\n");
        exit(1);
    }
    if (tokenActual.tipo == TOKEN_PALABRA_CLAVE && strcmp(tokenActual.valor.cadena, "LIENZO") == 0) { //Le agregue que sea == "LIENZO" xq se rompería a futuro si agregamos otra palabra clave. Y en nuestra especificación decimos "...mientras mantiene una estructura modular que facilita futuras expansiones"
        Lienzo();
        verificarDimensionesLienzo(lienzoAnchoPorDefecto, lienzoAltoPorDefecto);
    }

    Figura* listaFiguras = Figuras();

    *lienzoAncho = lienzoAnchoPorDefecto;
    *lienzoAlto = lienzoAltoPorDefecto;
    //*unidad = unidadPorDefecto;
    strcpy(unidad, unidadPorDefecto);

    return listaFiguras;
}

// <lienzo> ::= "LIENZO" <ancho> <alto> "."
static void Lienzo() {
    //<lienzo>
    Match(TOKEN_PALABRA_CLAVE);

    //<ancho>
    if (tokenActual.tipo != TOKEN_CONSTANTE)
        errorSintactico("Se esperaba una constante para el ancho del lienzo");
    lienzoAnchoPorDefecto = tokenActual.valor.entero;

    //<alto>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE)
        errorSintactico("Se esperaba una constante para el alto del lienzo");
    lienzoAltoPorDefecto = tokenActual.valor.entero;

    //<unidad>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_UNIDAD)
        errorSintactico("Se esperaba una unidad válida");
    unidadPorDefecto = tokenActual.valor.cadena;

    //.
    tokenActual = getNextToken();
    Match(TOKEN_DELIMITADOR);
}

    // <figura>*
static Figura* Figuras() {
    Figura* primeraFigura = NULL;
    Figura* figuraActual = NULL;

    while (tokenActual.tipo == TOKEN_FIGURA_CIRCULO || tokenActual.tipo == TOKEN_FIGURA_ELIPSE || tokenActual.tipo == TOKEN_FIGURA_LINEA || tokenActual.tipo == TOKEN_FIGURA_RECTANGULO || tokenActual.tipo == TOKEN_FIGURA_TEXTO) {
        Figura* nuevaFigura = FiguraElemento();
        
        //Se empieza por armar la cabeza de la lista
        if (primeraFigura == NULL) {
            primeraFigura = nuevaFigura;
            figuraActual = nuevaFigura;
        //El resto
        } else {
            figuraActual->siguiente = nuevaFigura;
            figuraActual = nuevaFigura;
        }
    }

    return primeraFigura;
}

// <figura> ::= <rectangulo> "."| <circulo> "."| <elipse> "."| <linea> "."| <texto> "."
static Figura* FiguraElemento() {
    Figura* figura = NULL;

    switch(tokenActual.valor.cadena[0]) {
        case 'R': 
            figura = Rectangulo(); 
        break;
        case 'C': 
            figura = Circulo(); 
        break;
        case 'E': 
            figura = Elipse(); 
        break;
        case 'L': 
            figura = Linea();
        break;
        case 'T': 
            figura = Texto(); 
        break;
        default:
            errorSintactico("Figura no válida");
    }

    // DESCOMENTALO O USALO SI QUIERES PROBAR DE QUE NO SE ESTA AVANZANDO AL PROX TOKEN
    // printf("Aver DELIMITADOR\n");
    // printf("%d\n", tokenActual.tipo);
    tokenActual = getNextToken();
    Match(TOKEN_DELIMITADOR);

    return figura;
}

//<rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> [opt <color>] 
static Figura* Rectangulo() {
    Figura* figura = malloc(sizeof(Figura)); //(Figura*)malloc(sizeof(Figura))
    figura->tipo = RECTANGULO;
    figura->siguiente = NULL;

    // R
    Match(TOKEN_FIGURA_RECTANGULO); 

    // <coordenada>
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada x del rectángulo");
    }
    figura->propiedades.rectangulo.x = tokenActual.valor.entero;

    // <coordenada>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada y del rectángulo");
    }
    figura->propiedades.rectangulo.y = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.rectangulo.x, figura->propiedades.rectangulo.y, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);
    
    // <ancho>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para el ancho del rectángulo");
    }
    figura->propiedades.rectangulo.ancho = tokenActual.valor.entero;

    // <alto>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para el alto del rectángulo");
    }
    figura->propiedades.rectangulo.alto = tokenActual.valor.entero;
    
    analizarDimensionesRectangulo(figura->propiedades.rectangulo.x, figura->propiedades.rectangulo.y, figura->propiedades.rectangulo.ancho, figura->propiedades.rectangulo.alto, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    
    // <color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        figura->propiedades.rectangulo.color = obtenerColor(tokenActual);
        tokenActual = getNextToken();
    } else {
        figura->propiedades.rectangulo.color = "black";
    }

    return figura;
}

//<circulo> ::= "C" <coordenada> <coordenada> <radio> [opt <color>] 
static Figura* Circulo() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = CIRCULO;
    figura->siguiente = NULL;

    // C
    Match(TOKEN_FIGURA_CIRCULO); 
    
    //<coordenada>
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada x del círculo");
    }
    figura->propiedades.circulo.cx = tokenActual.valor.entero;

    //<coordenada>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada y del círculo");
    }
    figura->propiedades.circulo.cy = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.circulo.cx, figura->propiedades.circulo.cy, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    //<radio>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para el radio del círculo");
    }
    figura->propiedades.circulo.radio = tokenActual.valor.entero;

    analizarDimensionesCirculo(figura->propiedades.circulo.cx, figura->propiedades.circulo.cy, figura->propiedades.circulo.radio, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        figura->propiedades.circulo.color = obtenerColor(tokenActual);
        tokenActual = getNextToken();
    } else {
        figura->propiedades.circulo.color = "black";
    }

    return figura;
}

//<elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> [opt <color>] 
static Figura* Elipse() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = ELIPSE;
    figura->siguiente = NULL;

    // E
    Match(TOKEN_FIGURA_ELIPSE); 

    //<coordenada>
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada x de la elipse");
    }
    figura->propiedades.elipse.cx = tokenActual.valor.entero;

    //<coordenada>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada y de la elipse");
    }
    figura->propiedades.elipse.cy = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.elipse.cx, figura->propiedades.elipse.cy, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    //<radioX>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para el radioX de la elipse");
    }
    figura->propiedades.elipse.rx = tokenActual.valor.entero;

    //<radioY>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para el radioY de la elipse");
    }
    figura->propiedades.elipse.ry = tokenActual.valor.entero;

    analizarDimensionesElipse(figura->propiedades.elipse.cx, figura->propiedades.elipse.cy, figura->propiedades.elipse.rx, figura->propiedades.elipse.ry, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        figura->propiedades.elipse.color = obtenerColor(tokenActual);
        tokenActual = getNextToken();
    } else {
        figura->propiedades.elipse.color = "black";
    }

    return figura;
}

//<linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> [opt <grosor>] [opt <color>] 
static Figura* Linea() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = LINEA;
    figura->siguiente = NULL;

    // L
    Match(TOKEN_FIGURA_LINEA); 

    //<coordenada>
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada x1 de la línea");
    }
    figura->propiedades.linea.x1 = tokenActual.valor.entero;

    //<coordenada>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada y1 de la línea");
    }
    figura->propiedades.linea.y1 = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.linea.x1, figura->propiedades.linea.y1, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    //<coordenada>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada x2 de la línea");
    }
    figura->propiedades.linea.x2 = tokenActual.valor.entero;

    //<coordenada>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada y2 de la línea");
    }
    figura->propiedades.linea.y2 = tokenActual.valor.entero;

    checkInsideCanvas(figura->propiedades.linea.x2, figura->propiedades.linea.y2, lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    //<grosor>
    tokenActual = verSiguienteTokenSinConsumir(); //IMPORTANTEEE: Esta función espia es util cuando tenemos opciones o mas de un camino en una produccion de la BNF
    if (tokenActual.tipo == TOKEN_CONSTANTE) {
        tokenActual = getNextToken();
        figura->propiedades.linea.grosor = tokenActual.valor.entero;
        tokenActual = verSiguienteTokenSinConsumir();
    } else {
        figura->propiedades.linea.grosor = 1;
    }

    //<color>
    if (tokenActual.tipo == TOKEN_COLOR) {
        tokenActual = getNextToken();
        figura->propiedades.linea.color = obtenerColor(tokenActual);
    } else {
        figura->propiedades.linea.color = "black";
    }

    return figura;
}

//<texto> ::= "T" <coordenada> <coordenada> [opt <tamaño>] [opt <color>] "\""<contenido>"\"" 
static Figura* Texto() {
    Figura* figura = malloc(sizeof(Figura));
    figura->tipo = TEXTO;
    figura->siguiente = NULL;

    //T
    Match(TOKEN_FIGURA_TEXTO); 

    //<coordenada>
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada x del texto");
    }
    figura->propiedades.texto.x = tokenActual.valor.entero;

    //<coordenada>
    tokenActual = getNextToken();
    if (tokenActual.tipo != TOKEN_CONSTANTE) {
        errorSintactico("Se esperaba una constante para la coordenada y del texto");
    }
    figura->propiedades.texto.y = tokenActual.valor.entero;
    
    checkInsideCanvas(figura->propiedades.texto.x, figura->propiedades.texto.y ,lienzoAnchoPorDefecto, lienzoAltoPorDefecto);

    //<tamaño>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_CONSTANTE) {
        tokenActual = getNextToken(); //Ahora fue visto, regresa
        figura->propiedades.texto.tamanio = tokenActual.valor.entero;
    } else {
        figura->propiedades.texto.tamanio = 20; // Valor por defecto
    }

    //<color>
    tokenActual = verSiguienteTokenSinConsumir();
    if (tokenActual.tipo == TOKEN_COLOR) {
        figura->propiedades.texto.color = obtenerColor(tokenActual);
        tokenActual = getNextToken();
    } else {
        figura->propiedades.texto.color = "black";
    }

    //<contenido>
    tokenActual = getNextToken();
    if (tokenActual.tipo == TOKEN_LITERAL_TEXTO) {
        figura->propiedades.texto.contenido = obtenerLiteralTexto(tokenActual);
        //tokenActual = getNextToken();
    } else {
        errorSintactico("Se esperaba un contenido de texto entre comillas");
    }

    return figura;
}

static const char* obtenerColor(Token token) {
    if (token.tipo == TOKEN_COLOR) {
        if (strcmp(token.valor.cadena, "rojo") == 0) {
            return "red";
        } else if (strcmp(token.valor.cadena, "verde") == 0) {
            return "green";
        } else if (strcmp(token.valor.cadena, "azul") == 0) {
            return "blue";
        } else if (strcmp(token.valor.cadena, "amarillo") == 0) {
            return "yellow";
        } else if (strcmp(token.valor.cadena, "negro") == 0) {
            return "black";
        } else if (strcmp(token.valor.cadena, "blanco") == 0) {
            return "white";
        }

        errorSintactico("Color no reconocido");
        return NULL;
    }
    
    errorSintactico("El color seleccionado no existe");
    return NULL;
}

static const char* obtenerLiteralTexto(Token token) {
    if (token.tipo == TOKEN_LITERAL_TEXTO) {
        return token.valor.cadena;
    }
    
    errorSintactico("La cadena de texto no es correcta");
    return NULL;
}

static void Match(TipoToken tokenTipo) {
    if(tokenActual.tipo != tokenTipo) {
        errorSintactico("No conciden los tipos de token.");
    }

    tokenActual = getNextToken();
}