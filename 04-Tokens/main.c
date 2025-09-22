#include "contrato.h"

int main(void) {

    for(int c; (c = getchar()) != EOF ; ){
        if(c == ' ' || c == '\n')
            continue;
        printf("%c \n", c);

        Token nuevoToken = crearToken(c);
        imprimirToken(nuevoToken);
        printf("\n");
    }
    
    return 0;
}