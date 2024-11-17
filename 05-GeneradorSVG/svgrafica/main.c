#include <stdio.h>
#include <stdlib.h>
#include "parser.h"  // Incluir la cabecera que tiene las definiciones y funciones del parser
#include "generadorDeCodigoSvg.H"


int main() {

    inicializarArboles();
    procesarTokens();
    generarCodigoSvg(arboles);
    liberarArboles(arboles);
    return 0;

}