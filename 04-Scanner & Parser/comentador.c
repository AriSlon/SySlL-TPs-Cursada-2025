#include "contrato.h"

// implementamos una solucion que usa recursividad en base al BNF de las clases
// se trabaja con una lista que tiene almacenada todos los tokens de la declaracion
// y un valor que indica la cantidad de tokens totales

// en base a eso vamos separando la declaracion en partes, indicandole a la funcion cual es su base y su tope
// por ejemplo en char (*(*x())[])(); realiza

/*
char (*(*x())[])(); separa el nombre del tipo de dato y el punto y coma del resto
     (*(*x())[])()  detecta que tiene una llamada a funcion por lo que la separa y analiza que es la funcion
     (*(*x())[])    dentro de "la funcion" hay paréntesis por lo que sabe que lo que hay dentro es un dcl
      *(*x())[]     detecta que hay 1 * y el resto es un direct-dcl
       (*x())[]     detecta que tiene unos corchete de lista por lo que los separa
       (*x())       hay paréntesis en "la lista" por lo que sabe que lo que hay dentro es un dcl
        *x()        detecta que hay 1 * y el resto es un direct-dcl
         x()        detecta que tiene una llamada a funcion por lo que la separa y analiza que es la funcion
         x          solamente hay un identificador por lo que termino

con cada corte se llama ya sea a dcl o direct_dcl 
indicandole cual es el "piso" y "techo" de lo que puede ver de la lista

char (*(*x())[])(); piso: 0, techo: 14 
     (*(*x())[])()  piso: 1, techo: 13 
     (*(*x())[])    piso: 1, techo: 11
      *(*x())[]     piso: 2, techo: 10
       (*x())[]     piso: 3, techo: 10
       (*x())       piso: 3, techo: 8
        *x()        piso: 4, techo: 7
         x()        piso: 5, techo: 7
         x          piso: 5, techo: 5

*/



// Funcion que retorna true si el token es un puntero
static bool puntero(int pos){
    return tokens[pos].tipo == operador && *(tokens[pos].lexema) == '*';
}

// Funcion que retorna true si el token es un caracter de puntiacion
static bool puntuacion(int pos, const char caracter){
    return tokens[pos].tipo == caracterPuntuacion && *(tokens[pos].lexema) == caracter;
}

static void dcl(int base, int tope);

// direct-dec:
//      name
//      (dcl)
//      direct-dec()
//      direct-dec[optional size]

static void direct_dcl(int base, int tope){
    // en base a los resultados esperados que vimos en clase, la funcion busca primero
    // si es una funcion o lista
    printf("\npiso: %2d | techo: %d\n", base, tope);
    if( puntuacion(tope, ')') && puntuacion(tope - 1, '(') ){   // direct-dcl()
        direct_dcl(base, tope - 2);
        printf("funcion que retorna ");
        return;
    }
    if( puntuacion(tope, ']') ){                                // direct-dcl[optional size]
        if(puntuacion(tope - 1, '[')){
            direct_dcl(base, tope - 2);
            printf("array de ");
        } else {
            direct_dcl(base, tope - 3);
            printf("array de %d ", tokens[tope - 1].entero);
        }
        return;
    }

    // si no fue ninguna de las 2, entonces o esta entre paréntesis
    // o es simplemente el identificador

    if(puntuacion(base, '(') && puntuacion(tope, ')'))          // (dec)
        dcl(base + 1, tope - 1);

                                                                // name
}

// dcl:
//      optional *'s direct-dcl

static void dcl(int base, int tope) {
    printf("\npiso: %2d | techo: %d\n", base, tope);
    int reps = 0;
    // se revisa cuantos * hay 
    for (int max = tope - base; reps < max && puntero(base + reps);)
        reps++;
    
    direct_dcl(base + reps, tope);
    
    while (reps--)
        printf("puntero a ");
}

// declaration:
//      name dcl

static void declaracion(){
    Token name = tokens[0];  
    dcl(1, cantidad-2);
    printf("%s", name.lexema);
}

void imprimirDeclaracion(){
    char* nombre;
    for(int i = 0; i < cantidad; i++){
        if(tokens[i].tipo == identificador)
            nombre = tokens[i].lexema;
        imprimirToken(tokens[i]);
    }
    printf("\n// %s: ", nombre);
    declaracion();
    putchar('\n');
}