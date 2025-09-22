#ifndef CONTRATO
#define CONTRATO

#include "stdio.h"

typedef enum {
    identificador,
    literal,
    cadenaLiteral,
    palabraReservada,
    operador,
    asignacion,
    caracterPuntuacion
} tipoToken;

typedef struct {
    tipoToken tipo;
    union {
        char* lexema;
        long long entero;
        long double flotante;
    };
} Token;

Token crearToken(int);
void imprimirToken();

#endif