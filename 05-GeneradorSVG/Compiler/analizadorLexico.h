// Tokens y Tipos de Tokes
typedef enum{
    // Figuras y constantes 
    TOKEN_RECTANGULO,
    TOKEN_CIRCULO,
    TOKEN_ELIPSE,
    TOKEN_LINEA,
    TOKEN_TEXTO,
    TOKEN_NUMERO,
    TOKEN_CADENATEXTO,
    // Opciones para atributo color
    TOKEN_COLOR_ROJO,
    TOKEN_COLOR_VERDE,
    TOKEN_COLOR_AZUL,
    TOKEN_COLOR_AMARILLO,
    TOKEN_COLOR_NEGRO,
    TOKEN_COLOR_BLANCO,
    // Palabra clave Lienzo, Delimitador, EOF, Comentario y para Errores
    TOKEN_LIENZO,
    TOKEN_PUNTO,
    TOKEN_FIN,
    TOKEN_COMENTARIO,
    TOKEN_ERROR   
} TokenType;

typedef struct {
    TokenType tipo;
    char *valorDeToken;
} Token;

Token getNextToken();