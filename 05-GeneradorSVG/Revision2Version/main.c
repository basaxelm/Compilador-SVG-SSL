#include "ParserNuevo.h"
#include "GeneradorDeCodigoNuevo.h"
#include "ManejadorDeErrores.h"
#include "Figura.h"

int main(void) {
    //Dimensiones del lienzo
    int ancho, alto;

    //Unidad de medida del lienzo y las figuras
    char unidad[50];

    Figura * figuras = UnidadDeTraduccion(&ancho, &alto, unidad);
    
    verificarErroresSemanticos();
    generarCodigoSvg(figuras, ancho, alto, unidad);
    liberarFigura(figuras);

    return 0;
}