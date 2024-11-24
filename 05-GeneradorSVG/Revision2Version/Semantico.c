#include "Semantico.h"
#include "ManejadorDeErrores.h"

static int lienzoAnchoMaxAdmisible = TAMANIO_LIENZO_ANCHO_MAX;
static int lienzoAltoMaxAdmisible = TAMANIO_LIENZO_ALTO_MAX;

void verificarDimensionesLienzo(int x, int y, int linea, int columna) {
    if (x > lienzoAnchoMaxAdmisible) {
        errorSemanticoLienzo("El ancho del lienzo supera el máximo admisible", linea, columna);
    }
    if (y > lienzoAltoMaxAdmisible) {
        errorSemanticoLienzo("El alto del lienzo supera el máximo admisible", linea, columna);
    }
}

void checkInsideCanvas(int x, int y, int anchoLienzo, int altoLienzo, int linea, int columna){
    if(x < 0 || x > anchoLienzo){
        errorSemantico("La coordenada X de la figura se encuentra por fuera del lienzo definido", linea, columna);
    }
    if(y<0 || y>altoLienzo){
        errorSemantico("La coordenada y de la figura se encuentra por fuera del lienzo definido", linea, columna);
    }
}

void analizarDimensionesRectangulo(int x, int y, int ancho, int alto, int anchoLienzo, int altoLienzo, int linea, int columna){

     if(x + ancho > anchoLienzo){
        errorSemantico("El ancho definido hace que el rectángulo salga del lienzo", linea, columna);
    }

    if (y + alto > altoLienzo){
        errorSemantico("El alto definido hace que el rectángulo salga del lienzo", linea, columna);
    }
}

void analizarDimensionesCirculo(int cx, int cy, int radio, int anchoLienzo, int altoLienzo, int linea, int columna){

    if (cx + radio > anchoLienzo || cy + radio > altoLienzo ||
        cx - radio < 0 || cy - radio < 0){
        errorSemantico("El radio definido hace que el círculo salga del lienzo", linea, columna);
    }
}

void analizarDimensionesElipse(int cx, int cy, int rx, int ry, int anchoLienzo, int altoLienzo, int linea, int columna){

    if (cx + rx > anchoLienzo || cx - rx < 0){
        errorSemantico("El radio del eje X de la elipse sale de los limites del lienzo definido", linea, columna);
    }

    if (cy + ry > altoLienzo || cy - ry < 0){
        errorSemantico("El radio en el eje Y de la elipse sale de los limites del lienzo definido", linea, columna);
    }
}

void analizarDimensionesLinea(int x2, int y2, int anchoLienzo, int altoLienzo, int linea, int columna){
    if(x2 < 0 || x2 > anchoLienzo){
        errorSemantico("La coordenada X2 de la figura se encuentra por fuera del lienzo definido", linea, columna);
    }
    if(y2<0 || y2>altoLienzo){
        errorSemantico("La coordenada y2 de la figura se encuentra por fuera del lienzo definido", linea, columna);
    }
}
