#include <stdio.h>

void estado_in (int *nl, int *nc, int *nw);     //estado_in: dentro de una palabra
void estado_out (int *nl, int *nc, int *nw);    //estado_out: fuera de una palabra

void estado_in (int *nl, int *nc, int *nw){
    int c;
    c = getchar();

    if (c == EOF) return;

    ++(*nc);

    switch (c){
        case '\n':  //en caso de una nueva linea
            ++(*nl);
            estado_out (nl, nc,nw);
            break;
        case ' ':   //en caso de tener un espacio
        case '\t':  //en ncaso de un tabulador
            estado_out (nl, nc, nw);
            break;
        default:    //en cualquier otro caso...
            estado_in(nl,nc,nw);
            break;
    }
}

void estado_out (int *nl, int *nc, int *nw){
    int c;
    c = getchar();  //leo caracter de entrada
    if (c==EOF) return; //si se alcanza el final de archivo retorna

    ++(*nc);

    switch (c){
        case '\n':  //si tengo una nueva linea
            ++(*nl);
            estado_out(nl,nc,nw);
            break;
        case ' ':   //si tengo un espacio
        case '\t':  //si tengo un tabulador
            estado_out(nl,nc,nw);
            break;
        default:    //en cualquier otro caso
            ++(*nw);
            estado_in(nl,nc,nw);
            break;
    }
}


int main(){

    //inicializo contadores en 0
    int nl = 0;
    int nc = 0;
    int nw = 0;

    estado_out(&nl,&nc,&nw);    //se inicia el proceso en estado OUT

    printf("%d %d %d\n", nl, nc, nw);
    
    return 0;
}
