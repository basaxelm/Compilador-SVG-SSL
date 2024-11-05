#include <stdbool.h>
#include "analizadorLexico.h"
#include "analizadorSemantico.h"
#include "emisorSvg.h"
#include "manejadorDeErrores.h"

/* <unidad-de-traduccion> ::= <lienzo> [opt] <figura>* */
void unidadDeTraduccion () {
    lienzo();
    figura();
    match(TOKEN_FIN);
}

/* <lienzo>  ::= "LIENZO" <ancho> <alto> "." */
void lienzo () {
    Token token = getNextToken();

    switch (token.tipo)
    {
    case TOKEN_LIENZO:
        Match(TOKEN_NUMERO); Match(TOKEN_NUMERO); Match(TOKEN_NUMERO);
        break;
    default:
        lienzoPorDefecto();
        break;
    }
}

void figura () {
    while(1) 
    {
        switch (getNextToken().tipo)
        {
        case TOKEN_RECTANGULO: 
        case TOKEN_CIRCULO: 
        case TOKEN_ELIPSE: 
        case TOKEN_LINEA: 
        case TOKEN_CADENATEXTO:
            definicion();
            break;
        
        default:
            return;
            break;
        }
    }
}

void definicion () {
    Token token = getNextToken();

    switch (token.tipo)
    {
    case TOKEN_RECTANGULO: case TOKEN_ELIPSE:  
        Match(TOKEN_NUMERO); Match(TOKEN_NUMERO); 
        Match(TOKEN_NUMERO); Match(TOKEN_NUMERO);
        color();
        Match(TOKEN_PUNTO);
        break;
    
    case TOKEN_CIRCULO:
        Match(TOKEN_NUMERO); Match(TOKEN_NUMERO); 
        Match(TOKEN_NUMERO); 
        color();
        Match(TOKEN_PUNTO);
        break;

    case TOKEN_LINEA:
        Match(TOKEN_NUMERO); Match(TOKEN_NUMERO);  
        Match(TOKEN_NUMERO); Match(TOKEN_NUMERO);
        Match(TOKEN_NUMERO);
        color();
        Match(TOKEN_PUNTO);
        break;
    
    case TOKEN_TEXTO:
        Match(TOKEN_NUMERO); Match(TOKEN_NUMERO);  
        tamanio();
        color();
        Match(TOKEN_CADENATEXTO);
        Match(TOKEN_PUNTO);
        break;

    default:
        errorSintactico(token);
        break;
    }
}



