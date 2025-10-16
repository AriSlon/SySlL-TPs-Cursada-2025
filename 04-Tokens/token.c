#include "contrato.h"

bool fueLiteral = 0;

Token tokenCadena() {
    Token nuevo;
    nuevo.tipo = cadenaLiteral;
    nuevo.lexema = obtenerString();
    fueLiteral = 0;
    return nuevo;
};


Token tokenOperador(int c) {
    Token nuevo;
    nuevo.tipo = operador;
    nuevo.lexema = obtenerComparador(c);
    fueLiteral = 0;
    return nuevo;
}

Token tokenDesreferenciador() {
    Token nuevo;
    nuevo.tipo = operador;
    nuevo.lexema = malloc(2);
    nuevo.lexema[0] = '*';
    nuevo.lexema[1] = '\0';
    fueLiteral = 0;
    return nuevo;
}

Token tokenLiteral(int c) {
    Token nuevo; 
    nuevo.tipo = literal;

    if(c == '\'') {
        nuevo.entero = getchar();
        getchar();
    } else {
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
    }
    return nuevo;
}

Token tokenAsignacion() {
    Token nuevo; 
    nuevo.tipo = asignacion;
    char* c = calloc(1,2);
    c[0] = '=';
    nuevo.lexema = c;
    fueLiteral = 0;
    return nuevo;
}
Token tokenIdentificador(int c) {
    Token nuevo; 
    nuevo.tipo = identificador;
    nuevo.lexema = obtenerIdentificador(c);

    if(esResevada(nuevo.lexema))
        nuevo.tipo = palabraReservada;
    
    fueLiteral = 0;
    return nuevo;
}
Token tokencaracterPuntuacion(int c) {
    Token nuevo; 
    nuevo.tipo = caracterPuntuacion;
    char* lex = malloc(2);
    lex[0] = c; lex[1] = 0;
    nuevo.lexema = lex;
    fueLiteral = 0;
    return nuevo;
}

bool esOperador(int c) {
    switch (c)
    {
    case '!':
    case '>':
    case '<':
        return 1;
    default:
        return 0;
    }
};

bool isOperation() {
    return fueLiteral;
}

Token crearToken(int c){
    switch (c){
    case '"':
        return tokenCadena();
    case '-':
        if(isOperation())
            return tokenOperador('-');
        return tokenLiteral(c);
    case '=':
        c = getchar();
        if(c == '='){
            ungetc(c, stdin);
            return tokenOperador('=');
        }
        ungetc(c, stdin);
        return tokenAsignacion();
    case '*':
        if(fueLiteral == 0){
            return tokenOperador('*');
        }
        else{

        }
        
    }

    if(esCaracter(c))
        return tokenIdentificador(c);
    if(esNumero(c) || c == '\'')
        return tokenLiteral(c);
    if(esOperador(c))
        return tokenOperador(c);
    return tokencaracterPuntuacion(c);
}

const char* tipoTokenToString(tipoToken t) {
    switch (t) {
        case identificador:      return "IDENTIFICADOR";
        case literal:            return "LITERAL";
        case cadenaLiteral:      return "CADENA LITERAL";
        case palabraReservada:   return "PALABRA RESERVADA";
        case operador:           return "OPERADOR";
        case asignacion:         return "ASIGNACION";
        case caracterPuntuacion: return "CARACTER PUNTUACION";
        default:                 return "DESCONOCIDO";
    }
}

void imprimirToken(Token t){
    if(t.tipo != literal)
        printf( "(%s, %s )", tipoTokenToString(t.tipo), t.lexema);
    else {
        if(t.ent)
            printf( "(%s, %lld )", tipoTokenToString(t.tipo), t.entero);    
        else
            printf( "(%s, %f )", tipoTokenToString(t.tipo), t.flotante);    
    }
}