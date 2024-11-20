#include "Figura.h"
#include "ValoresPorDefecto.h"


//valores maximos solo se usa en lo semantico (se puede modificar, puse valores random)
#define TAMANIO_LIENZO_ANCHO_MAX 1000
#define TAMANIO_LIENZO_ALTO_MAX 1000
static int lienzoAnchoMaxAdmisible = TAMANIO_LIENZO_ANCHO_MAX;
static int lienzoAltoMaxAdmisible = TAMANIO_LIENZO_ALTO_MAX;


//necesito estos valores del parser (como hacemos???)
int lienzoAnchoPorDefecto = TAMANIO_LIENZO_ANCHO_DEFAULT;
int lienzoAltoPorDefecto = TAMANIO_LIENZO_ALTO_DEFAULT;


//definiciones(para el .h)
void verificarDimensionesLienzo(int x,int y);
void analizarSemanticaFigura(Figura* figura);
void checkInsideCanvas(int x, int y, TipoFigura tipo);
void analizarSemanticaRectangulo(Figura* figura);
void analizarSemanticaCirculo(Figura* figura);
void analizarSemanticaElipse(Figura* figura);
void analizarSemanticaLinea(Figura* figura);
void analizarSemanticaTexto(Figura* figura);



//necesario para informar errores
const char* nombresFiguras[] = {
    "Rectángulo",
    "Círculo",
    "Elipse",
    "Línea",
    "Texto"
};




//el llamado se podria dar luego de la funcion Lienzo() de la UT?
void verificarDimensionesLienzo(int x, int y) {
    if (x > lienzoAnchoMaxAdmisible) {
        errorSemantico("El ancho del lienzo supera el máximo admisible.");
    }
    if (y > lienzoAltoMaxAdmisible) {
        errorSemantico("El alto del lienzo supera el máximo admisible.");
    }
}




void analizarSemanticaFigura(Figura* figura){
    switch(figura->tipo){
        case RECTANGULO:
            analizarSemanticaRectangulo(figura);
            break;
        case CIRCULO:
            analizarSemanticaCirculo(figura);
            break;
        case ELIPSE:
            analizarSemanticaElipse(figura);
            break;
        case LINEA:
            analizarSemanticaLinea(figura);
            break;
//entiendo que a esta altura no deberia llegar una figura desconocida
    }
}

void analizarSemanticaRectangulo(Figura* figura){
    checkInsideCanvas(figura->propiedades.rectangulo.x, figura->propiedades.rectangulo.y,figura->tipo);

     if(figura->propiedades.rectangulo.x + figura->propiedades.rectangulo.ancho>lienzoAnchoPorDefecto){
        errorSemanticoRectangulo("El ancho definido hace que el rectángulo salga del lienzo", figura->tipo);
    }

    if (figura->propiedades.rectangulo.y + figura->propiedades.rectangulo.alto > lienzoAltoPorDefecto){
        errorSemanticoRectangulo("El alto definido hace que el rectángulo salga del lienzo", figura->tipo);
    }
}


void analizarSemanticaCirculo(Figura* figura){
    checkInsideCanvas(figura->propiedades.circulo.cx, figura->propiedades.circulo.cy,figura->tipo);

    if (figura->propiedades.circulo.cx + figura->propiedades.circulo.radio > lienzoAnchoPorDefecto ||
        figura->propiedades.circulo.cy + figura->propiedades.circulo.radio > lienzoAltoPorDefecto ||
        figura->propiedades.circulo.cx - figura->propiedades.circulo.radio < 0 ||
        figura->propiedades.circulo.cy - figura->propiedades.circulo.radio < 0){
        errorSemanticoCirculo("El radio definido hace que el círculo salga del lienzo");
    }
}


void analizarSemanticaElipse(Figura* figura){
    checkInsideCanvas(figura->propiedades.elipse.cx, figura->propiedades.elipse.cy, figura->tipo);

    if (figura->propiedades.elipse.cx + figura->propiedades.elipse.rx > lienzoAnchoPorDefecto || 
        figura->propiedades.elipse.cx - figura->propiedades.elipse.rx < 0){
        errorSemanticoElipse("El radio en el eje X de la elipse se sale del lienzo permitido", 
        figura->tipo, figura->propiedades.elipse.cx, figura->propiedades.elipse.cy);
    }

    if (figura->propiedades.elipse.cy + figura->propiedades.elipse.ry > lienzoAltoPorDefecto || 
        figura->propiedades.elipse.cy - figura->propiedades.elipse.ry < 0){
        errorSemantico("El radio en el eje Y de la elipse se sale del lienzo permitido", 
        figura->tipo, figura->propiedades.elipse.cx, figura->propiedades.elipse.cy);
    }
}


// para linea serian dos checkInside?
void analizarSemanticaLinea(Figura* figura){
    checkInsideCanvas(figura->propiedades.linea.x1, figura->propiedades.linea.y1,figura->tipo);
    checkInsideCanvas(figura->propiedades.linea.x2, figura->propiedades.linea.y2,figura->tipo);
}


void analizarSemanticaTexto(Figura* figura){
    checkInsideCanvas(figura->propiedades.texto.x, figura->propiedades.texto.y,figura->tipo);
}

void checkInsideCanvas(int x, int y, TipoFigura tipo){
    if(x<0 || x>lienzoAnchoPorDefecto){
        errorInsideCanvas("La coordenada X está fuera del lienzo definido.", tipo, x, y);
    }
    if(y<0 || y>lienzoAltoPorDefecto){
        errorInsideCanvas("La coordenada Y está fuera del lienzo definido.", tipo, x, y);
    }
}












//funcion para manejador de errores

static void errorInsideCanvas(const char* mensajeError, TipoFigura tipoFigura, int x, int y){
    const char* nombresFiguras[] ={
        "Rectángulo",
        "Círculo",
        "Elipse",
        "Línea"
    };
//me gustaria agregar un contador para ser mas preciso al informar el error(veo dificil agregar numero de linea)
    printf("Error Semántico en %s(numero de figura): %s (Coordenada X: %d, Y: %d)\n", 
           nombresFiguras[tipoFigura], mensajeError, x, y);
}

//desarrollar las otras funciones