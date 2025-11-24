#include "token.h"

static const char *palabrasReservadas[] = {
    "auto", "bool", "break", "case", "char", "const", "continue", 
    "default", "do", "double", "else", "enum", "extern", 
    "float", "for", "goto", "if", "int", "inline", "long", 
    "return", "short", "signed", "sizeof", "static", 
    "struct", "switch", "typedef", "union", "unsigned", 
    "void", "while",
};
const int cantidadPalabrasReservadas = sizeof(palabrasReservadas) / sizeof(palabrasReservadas[0]);

TipoToken esTipoKeyword(char* string) {
    // sabiendo que los valores de los enum son ascendentes y empiezan en 0,
    // y la lista de palabras reservas esta en el mismo orden que en el enum
    // a pero el enum tiene 3 elementos iniciales
    for (int i = 0; i < cantidadPalabrasReservadas; i++) 
        if (strcmp(string, palabrasReservadas[i]) == 0)            
            return i + 3;
    return IDENTIFICADOR;
}

static inline bool esNumero(int c) {return c >= '0' && c <= '9';}
static inline bool esCaracter(int c) {
    bool mayuscula = c >= 'A' && c <= 'Z';
    bool minuscula = c >= 'a' && c <= 'z';
    return mayuscula || minuscula || c == '_';
}

static TipoToken charATipoToken(int c) {
    if(c == '(') {
        c = getchar();
        if(c == ')')
            return PARENTESIS;
        ungetc(c, stdin);
        return PARENTESIS_IZQ;
    }

    switch (c) {
        case ')': return PARENTESIS_DER;
        case '[': return CORCHETE_IZQ;
        case ']': return CORCHETE_DER;
        case '+': return SUMA;
        case '-': return RESTA;
        case '*': return ASTERISCO;
        case '/': return DIVISION;
        case '{': return LLAVE_IZQ;
        case '}': return LLAVE_DER;
        case '>': return MAYOR;
        case '<': return MENOR;
        case '=': return ASIGNACION;
        case ';': return CENTINELA;
        default: return ERROR;
    }
}

static Token TokenRestoDeCasos(int c) {
    Token token = { 0 };
    token.tipoToken = charATipoToken(c);

    token.valor.texto[0] = '-';
    
    token.lexema[0] = c;
    if(token.tipoToken == PARENTESIS)
        token.lexema[1] = ')';

    return token;
}

Token getNextToken(){
    Token token = { 0 };
    char c = getchar();
    
    // se ignoran los tabs, espacios y salto de lineas
    while(c == ' ' || c == '\t'|| c == '\n' || c == '\r')
        c = getchar();

    if(c == EOF){
        token.tipoToken = ERROR;
        token.valor.literal = -1;
        token.lexema[0] = 'E';
        token.lexema[1] = 'O';
        token.lexema[2] = 'F';
        return token;
    }
    int a['a'] = {0};

    if(esCaracter(c))
        return TokenIdentificador(c);
    if(esNumero(c) || c == '\'')
        return TokenLiteral(c);
    return TokenRestoDeCasos(c);
} 


