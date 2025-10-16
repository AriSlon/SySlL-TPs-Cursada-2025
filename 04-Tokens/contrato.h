#ifndef CONTRATO
#define CONTRATO

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define bool char

typedef enum {
    identificador,
    literal,
    cadenaLiteral,
    palabraReservada,
    operador,
    asignacion,
    caracterPuntuacion
} tipoToken; //EL tipo de dato 'tipopToken' puede tomar cualquiera de los valores del enum

typedef struct {
    tipoToken tipo;
    bool ent; //Creo que e suna flag
    union {    //La union lo que hace es que puede tomar cualuqiera de los 3 valores de abajo, pero solo uno a la vez. El valor del token puede ser un int un float o un string.
        char* lexema;
        long long entero;
        double flotante;
    };
} Token;

// token.c
Token crearToken(int);
void imprimirToken(Token);

// scanner.c
bool esNumero(int c);
bool esCaracter(int c);
bool esFlotante();
bool esResevada(char* string);

char* obtenerString();
char* obtenerComparador(int c);
char* obtenerIdentificador(int c);
#endif