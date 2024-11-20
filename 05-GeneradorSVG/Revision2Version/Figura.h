// Figura.h
#ifndef FIGURA_H
#define FIGURA_H

typedef enum {
    RECTANGULO,
    CIRCULO,
    ELIPSE,
    LINEA,
    TEXTO
} TipoFigura;

typedef struct Figura {
    TipoFigura tipo;
    
    union {
        struct {
            int x, y, ancho, alto;
            const char* color;
        } rectangulo;
        struct {
            int cx, cy, radio;
            const char* color;
        } circulo;
        struct {
            int cx, cy, rx, ry;
            const char* color;
        } elipse;
        struct {
            int x1, y1, x2, y2, grosor;
            const char* color;
        } linea;
        struct {
            int x, y, tamanio;
            const char* color;
            const char* contenido;
        } texto;
    } propiedades;

    struct Figura* siguiente;
} Figura;

#endif // FIGURA_H
