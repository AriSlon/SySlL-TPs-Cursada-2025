#include "contrato.h"

Token tokens[MAXIMA_CANTIDAD_TOKENS] = { 0 };
int cantidad = 0;

int main(void) {
    for(int c; (c = getchar()) != EOF ; ){
        if(c == ' ' || c == '\n')
            continue;
        Token nuevoToken = crearToken(c);
        
        tokens[cantidad++] = nuevoToken;  
        if(nuevoToken.tipo == caracterPuntuacion && *(nuevoToken.lexema) == ';'){
            imprimirDeclaracion();
            cantidad = 0;
        } 
    }
    
    return 0;
}