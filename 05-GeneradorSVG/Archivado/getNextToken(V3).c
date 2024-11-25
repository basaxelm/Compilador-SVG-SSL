#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum{
    //TOKEN_FIGURA,
    TOKEN_RECTANGULO,
    TOKEN_CIRCULO,
    TOKEN_ELIPSE,
    TOKEN_LINEA,
    TOKEN_TEXTO,
    TOKEN_NUMERO,
    TOKEN_CADENA,
    //TOKEN_COLOR,
    TOKEN_COLOR_ROJO,
    TOKEN_COLOR_VERDE,
    TOKEN_COLOR_AZUL,
    TOKEN_COLOR_AMARILLO,
    TOKEN_COLOR_NEGRO,
    TOKEN_COLOR_BLANCO,
    //TOKEN_BASE,
    TOKEN_SET,
    TOKEN_ASIGNACION_FIGURA,
    TOKEN_COMPLETAR_ATRIBUTOS,
    TOKEN_REFERENCIA,
    TOKEN_IDENTIFICADOR,
    TOKEN_PUNTO,
    TOKEN_FIN,
    TOKEN_COMENTARIO,
    TOKEN_VARIABLE,         //AGREGAR A ESPECIFICACION VARIABLE
    TOKEN_ERROR    
}tokenType;

typedef struct{
    tokenType tipo;
    char lexema[256];   //segun el valor max admitido en cadenas
}token;

token getNextToken(){
    
    char c = getchar();     //inicio
    token token;

    while(isspace(c)){      //ignorar espacios en blanco
        c=getchar();
    }

    /*if(c=='R'||c=='C'||c=='E'||c=='L'||c=='T'){    //llega el primer caracter
        token.tipo = TOKEN_FIGURA;
        token.lexema[0]=c;
        token.lexema[1]='\0';
    }*/

     // Analisis de figuras
    if (c == 'R') {  // Rectangulo
        token.tipo = TOKEN_RECTANGULO;
        strcpy(token.lexema, "R");
    } else if (c == 'C') {  // Circulo
        token.tipo = TOKEN_CIRCULO;
        strcpy(token.lexema, "C");
    } else if (c == 'E') {  // Elipse
        token.tipo = TOKEN_ELIPSE;
        strcpy(token.lexema, "E");
    } else if (c == 'L') {  // Linea
        token.tipo = TOKEN_LINEA;
        strcpy(token.lexema, "L");
    } else if (c == 'T') {  // Texto
        token.tipo = TOKEN_TEXTO;
        strcpy(token.lexema, "T");
    }
    //Analisis de palabra clave SET              ->           REVISAR COMO MANEJO IDENTIFICADORES SI PUEDE EMPEZAR CON MAYUSCULA O SOLO MINUSCULA (VER COMO AFECTA A LA PARTE DE COLOR E IDENTIFICADOR)
    else if (c=='S') {
    ungetc(c, stdin); // Volver a poner el carácter en la entrada
    scanf("%s", token.lexema); // Leer la palabra completa y almacenar

    if (strcmp(token.lexema, "SET") == 0) {     // Comparar la palabra leída con "SET"
        token.tipo = TOKEN_SET;
    } else {
        token.tipo = TOKEN_ERROR;
        strcat(token.lexema, ": Error, palabra no válida");
    }
}
    //Analisis de numeros
    else if(isdigit(c)){
        ungetc(c, stdin);
        scanf("%s",token.lexema);   //leo caracteres hasta hallar un espacio, tab o salto de linea y almaceno en lexema
        token.tipo= TOKEN_NUMERO;
    }
    //Analisis de cadenas de texto(contenido)
    else if(c=='"'){
        int i=0;
        token.lexema[i++]=c;
        while((c=getchar())!='"' && c!=EOF){
            token.lexema[i++]=c;
        }
        if(c= '"'){
            token.lexema[i++]=c;
            token.lexema[i++]='\0';
            token.tipo= TOKEN_COMENTARIO;
        }else{
            token.tipo=TOKEN_ERROR;
            strcpy(token.lexema, "ERROR: comilla de cierre no encontrada");
        }
    }






    //ver que hacer recibe un comentario???
    //Analisis comentarios #(por linea) y ##(varias lineas)
    else if (c == '#') { // Posible comentario
        char next = getchar(); // Leo el siguiente caracter
        if (next == '#') { // ingreso al caso de comentarios de varias lineas
            int i = 0;
            token.lexema[i++] = c; // Agrego el primer #
            token.lexema[i++] = next; // Agrego el segundo #
            while (1) {
                c = getchar();
                if (c == EOF) {
                    token.tipo = TOKEN_ERROR; // No se encontro el cierre del comentario
                    strcpy(token.lexema, "Error: comentario de multiples lineas no cerrado");
                    return token;
                }
                token.lexema[i++] = c; // Agregar los caracteres del comentario
                if (c == '#' && (c = getchar()) == '#') {       //analizo si lego al caso de cierre
                    token.lexema[i++] = '#'; // agregar el cierre ##
                    token.lexema[i] = '\0'; // termino la cadena
                    token.tipo = TOKEN_COMENTARIO;
                    return token; // Comentario cerrado
                }
                ungetc(c, stdin); // si el ultimo c = getchar() no fuera # vuelvo el caracter a la entrada y vuelvo a leer el caracter
            }
        } else { // Comentario de una línea
            ungetc(next, stdin); // si next no es # estoy en el caso de una linea y regreso el caracter leido a la entrada
            int i = 0;
            token.lexema[i++] = '#'; // agrego al lexema el primer #
            while ((c = getchar()) != '\n' && c != EOF) {
                token.lexema[i++] = c; // Agrego el resto de caracteres del comentario
            }
            token.lexema[i] = '\0'; // terminar la cadena
            token.tipo = TOKEN_COMENTARIO;
        }
    }





    //Analisis de base
    else if(c=='='){
        token.tipo=TOKEN_ASIGNACION_FIGURA;
        strcpy(token.lexema, "=");
    }
    //Analisis operador referencia(@)
    else if (c == '@') {
        token.tipo= TOKEN_REFERENCIA;
        strcpy(token.lexema, "@");
    } 
    //Analisis operador :: para completar atributos
    else if (c==':') {
        char next=getchar();
        if (next==':') {
            token.tipo = TOKEN_COMPLETAR_ATRIBUTOS;
            strcpy(token.lexema, "::");
        } else {
            ungetc(next, stdin);
            token.tipo = TOKEN_ERROR;
            strcpy(token.lexema, "Error: ':' inesperado");
        }
    }
    //Analisis de punto fin de sentencia
    else if (c == '.') {
        token.tipo= TOKEN_PUNTO;
        strcpy(token.lexema, ".");
    }
    //Amnalisis de variables
    else if(c=='_'){
        token.tipo= TOKEN_VARIABLE;
        strcpy(token.lexema, "_");
    }
    //Analisis de colores
    else if(islower(c)){            //puede ser un color o identificador
        ungetc(c, stdin); // Volver a poner el carácter en la entrada
        scanf("%s", token.lexema); // Leer la palabra completa y almacenar

        if (strcmp(token.lexema, "rojo")==0) {
            token.tipo = TOKEN_COLOR_ROJO;
        } else if (strcmp(token.lexema, "verde")==0) {
            token.tipo = TOKEN_COLOR_VERDE;
        } else if (strcmp(token.lexema, "azul")==0) {
            token.tipo = TOKEN_COLOR_AZUL;
        } else if (strcmp(token.lexema, "amarillo")==0) {
            token.tipo = TOKEN_COLOR_AMARILLO;
        } else if (strcmp(token.lexema, "negro")==0) {
            token.tipo = TOKEN_COLOR_NEGRO;
        } else if (strcmp(token.lexema, "blanco")==0) {
            token.tipo = TOKEN_COLOR_BLANCO;
        } else {
            token.tipo = TOKEN_IDENTIFICADOR;  // Si no es un color, lo tratamos como identificador
        }
    }
    //Fin de archivo
    else if (c == EOF) {
        token.tipo = TOKEN_FIN;
        strcpy(token.lexema, "EOF");
    } 
    //Entrada no valida
    else {
        token.tipo = TOKEN_ERROR;
        strcpy(token.lexema, "Entrada no válida");
    }

    return token;
}