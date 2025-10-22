#ifndef CONTRATO
#define CONTRATO

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define bool char
#define MAXIMA_CANTIDAD_TOKENS 20

// El tipo de dato 'tipoToken' puede tomar cualquiera de los valores del enum
// estos valores son los posibles tipos de token que acepta el programa
typedef enum {
    identificador,
    literal,
    cadenaLiteral,
    palabraReservada,
    operador,
    asignacion,
    caracterPuntuacion
} tipoToken; 

// la estructura Token
typedef struct {
    tipoToken tipo; // se usa para identificar el tipo de token
    bool ent;       // flag utilizada para diferenciar entero de flotante
    
    //La union lo que hace es que puede tomar cualuqiera de los 3 valores de abajo, 
    // pero solo uno a la vez. El valor del token puede ser un int un float o un string.
    union {    
        char* lexema;
        long long entero;
        double flotante;
    };
} Token;

// variables globales definidas en main.c
extern Token tokens[MAXIMA_CANTIDAD_TOKENS];    // lista global donde se almacenan los tokens
extern int cantidad;                            // contador de elementos de lista


// token.c
Token crearToken(int);      // crea el token en base al caracter recibido
void imprimirToken(Token);  // imprime en pantalla el contenido del token


// scanner.c
// funciones para poder definir el tipo de token en base al contexto

bool esNumero(int c);
bool esCaracter(int c);
bool esFlotante();
bool esResevada(char* string);
bool esOperador(int c);

// funciones encargadas de obtener un texto de mas de un caracter

char* obtenerString();
char* obtenerComparador(int c);
char* obtenerIdentificador(int c);

// declarador.c
// imprime una explicacion de la declaración
void imprimirDeclaracion(); 

#endif