#include <stdio.h>

int main() {
    int c;  
    int nl = 0;  
    int nc = 0;  
    int nw = 0; 
    enum { OUT, IN } state = OUT;  // Estado inicial

    while ((c = getchar()) != EOF) {
        ++nc;
        if (c == '\n')
            ++nl;

        if (state == OUT) {
            if (c == ' ' || c == '\t' || c == '\n')
                goto OUT_STATE;
            else
                goto IN_STATE;
        } else {
            if (c == ' ' || c == '\t' || c == '\n')
                goto OUT_STATE;
        }
        continue;

        OUT_STATE:
            state = OUT;
            continue;

        IN_STATE:
            state = IN;
            ++nw;
            continue;
    }
    
    printf("%d %d %d\n", nl, nc, nw);
}