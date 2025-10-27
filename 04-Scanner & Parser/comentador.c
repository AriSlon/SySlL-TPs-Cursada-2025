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

typedef enum {
    ok,             // esta bien
    sinProblemas,   // no era el objeto pero esta bien
    
    parNoAbierto,   // no hay (
    parNoCerrado,   // no hay )

    corNoAbierto,   // no hay [
    corNoCerrado,   // no hay ]

    sinTipo,        // no hay name
    sinCentinela,   // no hay ;
    sinIdent,       // no tiene identificador
    faltanTokens    // se esperan mas tokens de los que hay

} estado;

char buffer[255] = {0};
int ultimoChar = 0;

void imprimir(const char* texto){
    snprintf(buffer + ultimoChar, sizeof(buffer) - ultimoChar, "%s", texto);
    ultimoChar += strlen(texto);
}

// Funcion que retorna true si el token es un puntero
static bool puntero(int pos){ 
    return tokens[pos].tipo == operador && *(tokens[pos].lexema) == '*'; 
}
// Funcion que retorna true si el token es un caracter de puntiacion
static bool puntuacion(int pos, const char caracter){ 
    return tokens[pos].tipo == caracterPuntuacion && *(tokens[pos].lexema) == caracter; 
}

static estado dcl(int base, int tope);   
static estado direct_dcl(int base, int tope);


static estado lista(int base, int tope) {
    if( !puntuacion(tope, ']') ) { // si no es un ] o no es una lista o tiene un error  
        if( puntuacion(tope, '[') )
            return corNoCerrado;
        if( puntuacion(tope - 1, '[') )
            return corNoCerrado;
        return sinProblemas;
    }
        
    // tiene un ]

    if(puntuacion(tope - 1, '[')) {                 // caso [ ]
        estado res = direct_dcl(base, tope - 2);
        imprimir("array de ");
        return res;
    }
    
    if(tokens[tope - 1].tipo == literal) {          // caso [num]
        if( ! puntuacion(tope - 2, '['))               // fue num]
            return corNoAbierto;

        estado res = direct_dcl(base, tope - 3);
        
        snprintf(buffer + ultimoChar, sizeof(buffer) - ultimoChar, "array de %2d ", tokens[tope - 1].entero);
        ultimoChar += 12;
        return res;
    }

    return corNoAbierto;                           // fue ]
}

static estado funcion(int base, int tope){
    if( ! puntuacion(tope, ')') ){          // si no es ) o no era func o se olvido de ponerlo
        if( puntuacion(tope, '(') )         // se olvido de ponerlo
            return parNoAbierto;
        return sinProblemas;
    }

    // tiene un )

    if( ! puntuacion(tope - 1, '(') ) {     // si no puso un (
        if( puntuacion(base, '(') )         // probablemente sea un (dcl)
            // en caso de que sea un falso psotivo, com por ejemplo (*func)) 
            // cuando vaya a lo de dentro del paréntesis va a saltar el error
            return sinProblemas;
        else
            return parNoAbierto;
    }
    
    estado resultado = direct_dcl(base, tope - 2);
    imprimir("funcion que retorna ");
    return resultado;
}

// direct-dec:
//      name
//      (dcl)
//      direct-dec()
//      direct-dec[optional size]

static estado direct_dcl(int base, int tope){
    estado resultado;
    // en base a los resultados esperados que vimos en clase, la funcion busca primero
    // si es una funcion o lista

    resultado = funcion(base, tope);                    // direct-dec()
    if(resultado != sinProblemas)
        return resultado;

    resultado = lista(base, tope);                      // direct-dec[optional size]
    if(resultado != sinProblemas)
        return resultado;

    // si no fue ninguna de las 2, entonces o esta entre paréntesis
    // o es simplemente el identificador

    if(puntuacion(base, '(') && puntuacion(tope, ')'))  // (dec)
        return dcl(base + 1, tope - 1);

    if(tokens[base].tipo == identificador)
        return ok;                                          // name
    else {
        return sinIdent;
    }
}

// dcl:
//      optional *'s direct-dcl

static estado dcl(int base, int tope) {
    int reps = 0;
    // se revisa cuantos * hay 
    for (int i = base; i < tope && puntero(i); i++)
        reps++;
    
    estado resultado = direct_dcl(base + reps, tope);
    
    while (reps--)
        imprimir("puntero a ");
    
    return resultado;
}

// declaration:
//      name dcl

static estado declaracion(){
    Token name = tokens[0];
    
    if(name.tipo != palabraReservada)                   // no tiene name
        return sinTipo;
    
    if(! puntuacion(cantidad - 1, ';'))                 // no tiene ;
        return sinCentinela;

    estado resultado = dcl(1, cantidad-2);
    imprimir(name.lexema);
    return resultado;
}

const char* estado_a_string(estado e);

void imprimirDeclaracion(){
    for(int i = 0; i < ultimoChar; i++)
        buffer[i] = 0;
    ultimoChar = 0;
    
    char* nombre;
    for(int i = 0; i < cantidad; i++){
        if(tokens[i].tipo == identificador)
            nombre = tokens[i].lexema;
        imprimirToken(tokens[i]);
    }

    estado resultado = declaracion();
    
    if(resultado == ok)
        printf("\n// %s: %s\n", nombre, buffer);
    else
        printf("\n// ERROR en %s: %s\n", nombre, estado_a_string(resultado));
}


const char* estado_a_string(estado e) {
    switch (e) {
        case parNoAbierto:  return "falta un paréntesis de apertura '('";
        case parNoCerrado:  return "falta un paréntesis de cierre ')'";
        case corNoAbierto:  return "falta un corchete de apertura '['";
        case corNoCerrado:  return "falta un corchete de cierre ']'";
        case sinTipo:       return "falta el tipo o nombre esperado";
        case sinCentinela:  return "falta el centinela ';'";
        case faltanTokens:  return "se esperaban más tokens de los que hay";
        case sinIdent:      return "la declaracion no tiene identificador";
        default:            return "Error desconocido";
    }
}
