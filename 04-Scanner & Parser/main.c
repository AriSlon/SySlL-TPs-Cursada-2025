#include "contrato.h"

Token tokens[MAXIMA_CANTIDAD_TOKENS] = { 0 };
int cantidad = 0;

int main(void) {
    for(int c; (c = getchar()) != EOF ; ){
        if(c == '\n'){
            if(cantidad)
                imprimirDeclaracion();
            cantidad = 0; 
        } else {
            if(c == ' ')
                continue;
            Token nuevoToken = crearToken(c);
            tokens[cantidad++] = nuevoToken;  
        }
    }
    if(cantidad)
        imprimirDeclaracion();
    return 0;
}