#include <stdio.h>

main () {
while ((c=getchar()) != EOF)
    switch (state)
    {
    case PUT:
        switch (c)
        {
        case '\n':
            ++nc,
            ++nl;
            state = OUT;
            break;
        case '':
        case '\t':
            ++nc;
            state = OUT;
            break;
        default:
            ++nc;
            state = IN;
        }
        break;
    default:
        break;
        switch (c)
        {
        case '\n':
            ++nc,
            ++nl;
            state = OUT;
            break;
        case '':
        case '\t':
            ++nc;
            state = OUT;
            break;
        default:
            ++nc;
            state = IN;
        }
    }
    printf("%d %d %d\n", nl, nc, nw);
return 0;
}