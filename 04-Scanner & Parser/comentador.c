#include "contrato.h"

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

static char buffer[255] = {0};
static int ultimoChar = 0;

void imprimir(const char* texto){
    snprintf(buffer + ultimoChar, sizeof(buffer) - ultimoChar, "%s", texto);
    ultimoChar += strlen(texto);
}

static bool esTokenPuntuacion(int pos, const char caracter){ 
    return tokens[pos].tipo == caracterPuntuacion && *(tokens[pos].lexema) == caracter; 
}

static bool esTokenOperador(int pos, const char caracter){ 
    return tokens[pos].tipo == operador && *(tokens[pos].lexema) == caracter; 
}


static estado dcl(int base, int tope);   
static estado direct_dcl(int base, int tope);


static estado lista(int base, int tope) {
    if( !esTokenOperador(tope, ']') ) { // si no es un ] o no es una lista o tiene un error  
        if( esTokenOperador(tope, '[') )
            return corNoCerrado;
        if( esTokenOperador(tope - 1, '[') )
            return corNoCerrado;
        return sinProblemas;
    }
        
    // tiene un ]

    if(esTokenOperador(tope - 1, '[')) {                 // caso [ ]
        estado res = direct_dcl(base, tope - 2);
        imprimir("array de ");
        return res;
    }
    
    if(tokens[tope - 1].tipo == literal) {          // caso [num]
        if( ! esTokenOperador(tope - 2, '['))               // fue num]
            return corNoAbierto;

        estado res = direct_dcl(base, tope - 3);
        
        snprintf(buffer + ultimoChar, sizeof(buffer) - ultimoChar, "array de %2d ", tokens[tope - 1].entero);
        ultimoChar += 12;
        return res;
    }

    return corNoAbierto;                           // fue ]
}

static estado funcion(int base, int tope){
    if( ! esTokenOperador(tope, ')') ){          // si no es ) o no era func o se olvido de ponerlo
        if( esTokenOperador(tope, '(') )         // se olvido de ponerlo
            return parNoAbierto;
        return sinProblemas;
    }

    // tiene un )

    if( ! esTokenOperador(tope - 1, '(') ) {     // si no puso un (
        if( esTokenOperador(base, '(') )         // probablemente sea un (dcl)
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
    if(base > tope)
        return faltanTokens;
    
    estado resultado = sinProblemas;
    // en base a los resultados esperados que vimos en clase, la funcion busca primero
    // si es una funcion o lista

    if(tope - base >= 3)
        resultado = funcion(base, tope);                    // direct-dec()
    
    if(resultado != sinProblemas)
        return resultado;

    if(tope >= 2)
        resultado = lista(base, tope);                      // direct-dec[optional size]
    
    if(resultado != sinProblemas)
        return resultado;

    // si no fue ninguna de las 2, entonces o esta entre paréntesis
    // o es simplemente el identificador

    if(esTokenOperador(base, '(') && esTokenOperador(tope, ')'))  // (dec)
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
    if(base > tope)
        return faltanTokens;

    int reps = 0;
    // se revisa cuantos * hay 
    for (int i = base; i < tope && esTokenOperador(i, '*'); i++)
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
    
    if(name.tipo != palabraReservada)           // no tiene name
        return sinTipo;
    
    if(! esTokenPuntuacion(cantidad - 1, ';'))  // no tiene ;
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
