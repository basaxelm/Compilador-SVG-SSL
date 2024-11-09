#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNIT_LEN 10 //Se puede plantear otra cantidad

// Definición de tipos de figuras
typedef enum { 
    RECTANGULO, 
    CIRCULO, 
    ELIPSE, 
    LINEA, 
    TEXTO } TipoFigura;

// Estructura base para una figura: de esta forma logro poder almacenar distintas figuras en un mismo array
typedef struct Figura {
    TipoFigura tipo; // Tipo de figura
} Figura;

// Estructura para un rectángulo
typedef struct Rectangulo {
    Figura base; // Base común
    int posX, posY;    // Coordenadas
    int ancho, alto;
    char color[20];
} Rectangulo;

// Estructura para un círculo
typedef struct Circulo {
    Figura base; // Base común
    int posX, posY;  // Centro
    int radio;
    char color[20];
} Circulo;

// Estructura para una elipse
typedef struct Elipse {
    Figura base; // Base común
    int posX, posY;  // Centro
    int radioX, radioY;
    char color[20];
} Elipse;

// Estructura para una línea
typedef struct Linea {
    Figura base; // Base común
    int posX1, posY1, posX2, posY2; // Puntos finales
    int grosor;
    char color[20];
} Linea;

// Estructura para un texto
typedef struct Texto {
    Figura base; // Base común
    int posX, posY;    // Coordenadas
    int tamanio;
    char color[20];
    char contenido[100];
} Texto;

// Estructura para el lienzo
typedef struct Lienzo {
    char unidad[MAX_UNIT_LEN];
    int ancho, alto;
    Figura** figuras;   // Array dinámico de punteros a figuras
    int cantidadFiguras;    // Cantidad de figuras en el array
    int capacidadFiguras; // Capacidad actual del array dinámico
} Lienzo;



/*
Nota: seria bueno poder definir el lienzo como la raiz del arbol y que las figuras esten un nivel por debajo,
Ademas esto me permitiria a futuro, si se quisiera agregar la posibilidad de definir mas lienzos: podria tener un array de lienzos
y que cada una tenga su propio array de figuras, evitando tener un solo array para todas las definiciones.

                                                     Lienzo
                                                       |     
                  _____________________________________|________________________________________
                  |                                   |      |      |         |               |
              figuras (Array dinámico de Figura,   unidad, ancho, alto, cantidadFiguras, capacidadFiguras
                  |   con una cantidad inicial x)
       ___________|___________________________________________________________________
       |            |               |              |                |               |
Rectangulo1     Circulo1        Elipse1          Linea1             Texto1          ...(mas figuras del lienzo)
       |            |               |              |                |
_______|____   _____|______   ______|____   _______|_____   ________|____
|  | | |  |    |  |  |  |     | |  | | |     |  | | | | |    | |  | | |        
posX, posY,   posX, posY,  posX, posY,       posX1, posY1,   posX, posY,
ancho, alto,  radio, color radioX, radioY,   posX2, posY2,   tamanio, color, 
color                       color            grosor, color   contenido

 */


void generarCodigoSvg(Lienzo *lienzo);
void imprimirFigura(Figura *figura, Lienzo *lienzo);
void imprimirRectangulo(Rectangulo *rect, Lienzo *lienzo);
void imprimirCirculo(Circulo *circulo, Lienzo *lienzo);
void imprimirElipse(Elipse *elipse, Lienzo *lienzo);
void imprimirLinea(Linea *linea, Lienzo *lienzo);
void imprimirTexto(Texto *texto, Lienzo *lienzo);




void generarCodigoSvg(Lienzo *lienzo) {
    // Cabecera de SVG (lienzo)
    printf("<svg width=\"%d%s\" height=\"%d%s\">\n", 
           lienzo->ancho, lienzo->unidad, lienzo->alto, lienzo->unidad);                    //Entiendo que xmlns=\"http://www.w3.org/2000/svg\" es necesario para que un navegador o procesador lo reconozca como svg
    
    // Procedo a imprimir todas las figuras
    for (int i = 0; i < lienzo->cantidadFiguras; i++) {
        imprimirFigura(lienzo->figuras[i], lienzo);
    }
    printf("</svg>\n"); //cierre
}



void imprimirFigura(Figura *figura, Lienzo *lienzo) {
    switch (figura->tipo) {
        case RECTANGULO:
            imprimirRectangulo((Rectangulo *)figura, lienzo);  //Paso el lienzo para agregar la unidad de medida
            break;
        case CIRCULO:
            imprimirCirculo((Circulo *)figura, lienzo);  
            break;
        case ELIPSE:
            imprimirElipse((Elipse *)figura, lienzo);  
            break;
        case LINEA:
            imprimirLinea((Linea *)figura, lienzo);  
            break;
        case TEXTO:
            imprimirTexto((Texto *)figura, lienzo);  
            break;
    }
}

// Función para imprimir el rectángulo
void imprimirRectangulo(Rectangulo *rect, Lienzo *lienzo) {
    printf("<rect x=\"%d%s\" y=\"%d%s\" width=\"%d%s\" height=\"%d%s\" fill=\"%s\" />\n",
           rect->posX, lienzo->unidad, rect->posY, lienzo->unidad,
           rect->ancho, lienzo->unidad, rect->alto, lienzo->unidad, rect->color);
}

// Función para imprimir el círculo
void imprimirCirculo(Circulo *circulo, Lienzo *lienzo) {
    printf("<circle cx=\"%d%s\" cy=\"%d%s\" r=\"%d%s\" fill=\"%s\" />\n",
           circulo->posX, lienzo->unidad, circulo->posY, lienzo->unidad,
           circulo->radio, lienzo->unidad, circulo->color);
}

// Función para imprimir la elipse
void imprimirElipse(Elipse *elipse, Lienzo *lienzo) {
    printf("<ellipse cx=\"%d%s\" cy=\"%d%s\" rx=\"%d%s\" ry=\"%d%s\" fill=\"%s\" />\n",
           elipse->posX, lienzo->unidad, elipse->posY, lienzo->unidad,
           elipse->radioX, lienzo->unidad, elipse->radioY, lienzo->unidad, elipse->color);
}

// Función para imprimir la línea
void imprimirLinea(Linea *linea, Lienzo *lienzo) {
printf("<line x1=\"%d%s\" y1=\"%d%s\" x2=\"%d%s\" y2=\"%d%s\" stroke-width=\"%d%s\" stroke=\"%s\" />\n",      
       linea->posX1, lienzo->unidad, linea->posY1, lienzo->unidad,
       linea->posX2, lienzo->unidad, linea->posY2, lienzo->unidad,
       linea->grosor, lienzo->unidad, linea->color);
}

// Función para imprimir el texto
void imprimirTexto(Texto *texto, Lienzo *lienzo) {
    printf("<text x=\"%d%s\" y=\"%d%s\" font-size=\"%d%s\" fill=\"%s\">%s</text>\n",
           texto->posX, lienzo->unidad, texto->posY, lienzo->unidad,
           texto->tamanio, lienzo->unidad, texto->color, texto->contenido);
}
















//POSIBLE FUNCION PARA AGREGAR UNA FIGURA AL ARRAY


//Al crear el lienzo establecer la cantidad inicial de memoria reservada para el array(capacidad), iniciando la cantidad con 10

/*
Nota: 
- Problema desperdcio de memoria:  Me puse a pensar que si definimos el array de figuras con una cantidad de 100, si al usuario se le ocurre 
dibujar solo una figura habria desperdicio de memoria (no es una locura pero es desperdicio al fin y al cabo).
- Problema de limitacion de uso: Ahora bien si definimos una cantidad de 50 para reducir este podible desperdicio, limitamos la cantidad de definiciones a 50 figura.
- Problema de rendimiento: Si quisiera resolverlo con arrays dinamicos podria pensar en solicitar memoria por cada figura nueva, pero si la capacidad inicial fuese 50, 
y la cantidad de figuras fuese 100, no seria lo ideal solicitar memoria 50 veces.
- Solucion: se podria establecer una capacidad inicial de 10, y en caso de necesitar mas espacio, en lugar de solicitar memoria para 1 figura, solicito para 10,
de esta forma en el peor de los casos estaria desperdiciando 9 espacios de memoria. EN BASE A ESTO DISEÑE agregarFigura().
*/


//SE IMPLEMENTARIA EN EL PARSER
void agregarFigura(Lienzo *lienzo,Figura *figura) {
    // Verificamos si hay espacio para agregar una nueva figura
    if (lienzo->cantidadFiguras == lienzo->capacidadFiguras) {
        // Si no hay espacio, redimensionamos el array con realloc (aumentamos en pasos de 10)
        int nuevaCapacidad = lienzo->capacidadFiguras + 10; // Aumentamos la capacidad en 10
        Figura **nuevoArray = realloc(lienzo->figuras, nuevaCapacidad * sizeof(Figura*));
        // Verificamos si realloc fue exitoso
        if (nuevoArray == NULL) {
            printf("Error al redimensionar el array de figuras.\n");
            return;  // Termina la ejecución si realloc falla
        }
        // Actualizamos el array y la capacidad
        lienzo->figuras =nuevoArray;
        lienzo->capacidadFiguras= nuevaCapacidad;
    }
    // Agregamos la figura al array
    lienzo->figuras[lienzo->cantidadFiguras]= figura;
    // Incrementamos el contador de figuras
    lienzo->cantidadFiguras++;
}





//SERIA BUENO AL FINAL DE LA TRADUCCION (siempre y cuando no haya ningun error) LIBERAR LOS RECURSOS USADOS EN EL ARBOL SINTACTICO

//SE IMPLEMENTARIA AL FINALIZAR EL MAIN (A CONTINUACION DEL GENERADOR DE CODIGO)
void liberarMemoria(Lienzo *lienzo) {
    // Pirmero liberamos cada figura dentro del lienzo
    for (int i = 0; i < lienzo->cantidadFiguras; i++) {
        free(lienzo->figuras[i]); // Liberamos la memoria de cada figura
    }
    // Liberamos el array de punteros a figuras
    free(lienzo->figuras);
    // Por ultimo liberamos el lienzo 
    free(lienzo);
}