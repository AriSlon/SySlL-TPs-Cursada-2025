// IMPLEMENTACION CON GOTO
#include <stdio.h>
/*
enum estados{
    INICIO,
    FIN,
    FUERA,

    // relaciondos a texto
    STRING,
    CARACTER,
    SECUENCIA_ESCAPE_CARACTER,
    SECUENCIA_ESCAPE_STRING,
    
    // relacionados a comentarios
    POSIBLE_COMENTARIO,
    COMENTARIO_MULTILINEA,
    COMENTARIO_UNA_LINEA,
    POSIBLE_CIERRE_MULTILINEA,
};*/

int main(){
    int caracter;
    
INICIO:
    switch(caracter = getchar()){
        case EOF:
            goto FIN;
        case '/':
            goto POSIBLE_COMENTARIO;
        case '\"':
            putchar(caracter);
            goto STRING;
        case '\'':
            putchar(caracter);
            goto CARACTER;
        default:
            putchar(caracter);
            goto FUERA;
    }

FUERA:
    switch(caracter= getchar()){
        case EOF:
            goto FIN;
        case '/':
            goto POSIBLE_COMENTARIO;
        case '\"':
            putchar(caracter);
            goto STRING;
        case '\'':
            putchar(caracter);
            goto CARACTER;
        default:
            putchar(caracter);
            goto FUERA;
    }

STRING:
    switch(caracter = getchar()){
        case '\"':
            putchar(caracter);
            goto FUERA;
        case '\\':
            putchar(caracter);
            goto SECUENCIA_ESCAPE_STRING;
        default:
            putchar(caracter);
            goto STRING;
    }

CARACTER:
    switch(caracter = getchar()){
        case '\'':
            putchar(caracter);
            goto FUERA;
        case '\\':
            putchar(caracter);
            goto SECUENCIA_ESCAPE_CARACTER;
        default:
            putchar(caracter);
            goto CARACTER;
    }

SECUENCIA_ESCAPE_STRING:
    caracter = getchar();
    putchar(caracter);
    goto STRING;
    
SECUENCIA_ESCAPE_CARACTER:
    caracter = getchar();
    putchar(caracter);
    goto CARACTER;


POSIBLE_COMENTARIO:
    switch(caracter = getchar()){
        case '/':
            putchar('\n');
            goto COMENTARIO_UNA_LINEA;
        case '*':
            putchar(' ');
            goto COMENTARIO_MULTILINEA;
        default:
            putchar('/');
            putchar(caracter);
            goto FUERA;
    }

COMENTARIO_MULTILINEA:
    switch(caracter = getchar()){
        case '*':
            goto POSIBLE_CIERRE_MULTILINEA;
        default:
            goto COMENTARIO_MULTILINEA;
    }

COMENTARIO_UNA_LINEA:
    switch(caracter = getchar()){
        case '\n':
            goto FUERA;
        case EOF:
            goto FIN;
        default:
            goto COMENTARIO_UNA_LINEA;
    }

POSIBLE_CIERRE_MULTILINEA:
    switch(caracter = getchar()){
        case '/':
            goto FUERA;
        default:
            goto COMENTARIO_MULTILINEA;
    }
FIN:
    return 0;
}