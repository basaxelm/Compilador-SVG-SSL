#include <stdio.h>

typedef enum { OUT, IN } State;

int main() {
    int c;  
    int nl = 0;  
    int nc = 0;  
    int nw = 0;  
    State state = OUT;  // Estado inicial de la máquina de estados

    while ((c = getchar()) != EOF) {
        switch (state) {
            case OUT:
                switch (c) {
                    case '\n':
                        ++nc;
                        ++nl;
                        break;
                    case ' ':
                    case '\t':
                        ++nc;
                        break;
                    default:
                        ++nc;
                        ++nw;
                        state = IN;
                        break;
                }
                break;
            case IN:
                switch (c) {
                    case '\n':
                        ++nc;
                        ++nl;
                        state = OUT;
                        break;
                    case ' ':
                    case '\t':
                        ++nc;
                        state = OUT;
                        break;
                    default:
                        ++nc;
                        break;
                }
                break;
        }
    }
    printf("%d %d %d\n", nl, nc, nw);  // Imprime el número de líneas, caracteres y palabras
    return 0;
}
