#ifndef CONTRATO
#define CONTRATO

#include "stdio.h"
#include "stdlib.h"


#define bool char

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
    bool ent;
    union {
        char* lexema;
        long long entero;
        long double flotante;
    };
} Token;

// token.c
Token crearToken(int);
void imprimirToken(Token);

// scanner.c
bool esNumero(int c);
bool esCaracter(int c);
bool esFlotante();


char* obtenerString();
char* obtenerComparador(int c);
char* obtenerIdentificador(int c);
#endif