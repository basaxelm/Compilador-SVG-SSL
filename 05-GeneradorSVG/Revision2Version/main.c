#include "ParserNuevo.h"
#include "GeneradorDeCodigoNuevo.h"
#include "Figura.h"

int main(void) {
    //Dimensiones del lienzo
    int ancho, alto;
    char unidad[50];
    Figura * figuras = UnidadDeTraduccion(&ancho, &alto, unidad);

    verificarErroresSemanticos();

    generarCodigoSvg(figuras, ancho, alto, unidad);

    liberarFigura(figuras);

    return 0;
}