#ifndef TOKEN_H
#define TOKEN_H

#include <stdlib.h>
#include <stdio.h>				 // FILE
#include <stdbool.h>			 // true, false
#include <string.h>

#define CaracteresMaximos 64

// Tipos de token que reconoce el analizador lexico (scanner). 
typedef enum {
    ERROR,			// Token no reconocido o EOF
    IDENTIFICADOR,	// identificadores
    LITERAL,		// literales

	// tokens de Keywords
	AUTO, BOOL, BREAK, CASE, CHAR, CONST, CONTINUE, 
	DEFAULT, DO, DOUBLE, ELSE, ENUM, EXTERN, 
	FLOAT, FOR, GOTO, IF, INT, INLINE, LONG, 
	RETURN, SHORT, SIGNED, SIZEOF, STATIC, 
	STRUCT, SWITCH, TYPEDEF, UNION, UNSIGNED, 
	VOID, WHILE,

	// tokens de operadores
	PARENTESIS, PARENTESIS_IZQ, PARENTESIS_DER, CORCHETE_IZQ,
	CORCHETE_DER, SUMA, RESTA, ASTERISCO, DIVISION,
	LLAVE_IZQ, LLAVE_DER, MAYOR, MENOR, ASIGNACION, CENTINELA

} TipoToken;

//Stuct del token
typedef struct {
    TipoToken tipoToken;
    
    union {     
        long long literal;  
        char texto[CaracteresMaximos];
    } valor;

    char lexema[CaracteresMaximos];
} Token;

extern Token    token_buffer[CaracteresMaximos];
extern int      token_cont;


Token getNextToken();
void printToken(Token token);
void ut();

#endif 