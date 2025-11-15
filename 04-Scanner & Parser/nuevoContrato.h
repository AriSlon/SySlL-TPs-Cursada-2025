#ifndef CONTRATO_H
#define CONTRATO_H

#include <stdio.h>     // FILE
#include <stdbool.h>   // true, false

#define MAX_TOKENS_POR_DECL 64

// Tipos de token que reconoce el analizador léxico (scanner). 
typedef enum {
    Identificador,      // nombres: x, p, funcion, size_t
    PalabraTipo,        // int, char, double, void
    ClaseAlmacenamiento,// static, extern
    Calificador,        // const, volatile
    Operador,           // *, &, etc
    Puntuacion,         // , ; ( ) [ ] { }
    Numero,             // literales numéricos 
    Cadena,             // texto 
    TokEOF,                // fin 
    LexError               // algo que no cumple ninguna regla léxica
} TokenType;

// Valor semántico asociado a un token.
typedef union {
    long        entero;    // literal entero, tamaños, etc.
    double      real;      // literal real (si la usás)
    const char *texto;     // identificadores, palabras clave, cadenas
} TokenValue;

//Stuct del token
typedef struct {
    TokenType   tipo;      // categoría 
    TokenValue  valor;     // valor asociado 
    const char *lexema;    // texto tal cual apareció en la entrada
} Token;

extern Token token_buffer[MAX_TOKENS_POR_DECL]; // MUCH 3.1 y 4.3
extern int   token_count;

FILE *SetSource(FILE *fuente); // MUCH 4.2 y K&R 5.12
FILE *GetSource(void);
bool GetNextToken(Token *t);

void imprimir_declaracion(FILE *out); // K&R 5.12 y MUCH 3.2.6

#endif 