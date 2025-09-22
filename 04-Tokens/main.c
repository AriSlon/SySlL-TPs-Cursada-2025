#include "contrato.h"

int main(void) {

    for(int c; (c = getchar()) != EOF ; ){
        if(c == ' ' || c == '\n')
            continue;

        Token nuevoToken = crearToken(c);
        imprimirToken(nuevoToken);
    }
    
    return 0;
}