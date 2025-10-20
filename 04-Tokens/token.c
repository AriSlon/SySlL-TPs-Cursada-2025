#include "contrato.h"

static char* crearCaracter(char caracter){
    char* c = calloc(1,2);
    c[0] = caracter;
    return c;
}

static Token tokenCadena() {
    Token nuevo;
    nuevo.tipo = cadenaLiteral;
    nuevo.lexema = obtenerString();
    return nuevo;
};

static Token tokenOperador(int c) {
    Token nuevo;
    nuevo.tipo = operador;
    nuevo.lexema = obtenerComparador(c);
    return nuevo;
}

static Token tokenLiteral(int c) {
    Token nuevo; 
    nuevo.tipo = literal;

    if(c == '\'') {
        nuevo.entero = getchar();
        getchar();
        return nuevo;
    }
    
    if(c != '-')
        ungetc(c, stdin);
     
    if(esFlotante()){
        nuevo.ent = 0;
        scanf("%lf", &(nuevo.flotante));
        if(c == '-')
            nuevo.flotante *= -1;
    } else{
        nuevo.ent = 1;
        scanf("%lld", &(nuevo.entero));
        if(c == '-')
            nuevo.entero *= -1;
    }
    
    return nuevo;
}

static Token tokenAsignacion() {
    Token nuevo; 
    nuevo.tipo = asignacion;
    nuevo.lexema = crearCaracter('=');
    return nuevo;
}

static Token tokenIdentificador(int c) {
    Token nuevo; 
    nuevo.tipo = identificador;
    nuevo.lexema = obtenerIdentificador(c);

    if(esResevada(nuevo.lexema))
        nuevo.tipo = palabraReservada;
    
    return nuevo;
}

static Token tokencaracterPuntuacion(int c) {
    Token nuevo; 
    nuevo.tipo = caracterPuntuacion;
    nuevo.lexema = crearCaracter(c);
    return nuevo;
}

Token crearToken(int c){

    switch (c){
    case '"':
        return tokenCadena();
    case '-':
        return tokenLiteral(c);
    case '=':
        c = getchar();
        ungetc(c, stdin);
        if(c == '=')
            return tokenOperador('=');
        return tokenAsignacion();
    case '*':
        return tokenOperador('*');
    }

    if(esCaracter(c))
        return tokenIdentificador(c);
    if(esOperador(c))
        return tokenOperador(c);
    if(esNumero(c) || c == '\'')
        return tokenLiteral(c);

    return tokencaracterPuntuacion(c);
}

void imprimirToken(Token t) {
    switch (t.tipo) {
        case literal:
            if (t.ent)
                printf("%lld", t.entero);
            else
                printf("%g", t.flotante); 
            break;
        case cadenaLiteral:
            printf("\"%s\"", t.lexema);
            break;
        case palabraReservada:
            printf("%s ", t.lexema);
            break;
        default:
            printf("%s", t.lexema);
            break;
    }
}