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

static Token TokenIdentificador(int c) {
    Token token = { 0 }; 
    
    int contador = 0;
    while((esNumero(c) || esCaracter(c)) && contador < 63){
        token.lexema[contador++] = c;
        c = getchar();
    }
    if(contador > 62) while(esNumero(c) || esCaracter(c)) c = getchar();
    ungetc(c, stdin);

    token.tipoToken = esTipoKeyword(token.lexema);

    if(token.tipoToken == IDENTIFICADOR)
        strncpy(token.valor.texto, token.lexema, CaracteresMaximos);
    else
        token.valor.texto[0] = '-';
    return token;
}

static Token TokenLiteral(int c){
    Token token = { 0 };
    token.tipoToken = LITERAL;

    if(c == '\''){
        c = getchar();
        token.valor.literal = c;
        getchar();  // retirar el ' faltante
        token.lexema[0] = '\'';
        token.lexema[1] = c;
        token.lexema[0] = '\'';
        return token;
    }

    int contador = 0;
    for(; esNumero(c) && contador < 63;){
        token.lexema[contador++] = c;
        c = getchar();
    }
    if(contador > 62) while(esNumero(c)) c = getchar();

    ungetc(c, stdin);
    token.valor.literal = atoi(token.lexema);

    return token;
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

static Token TokenEOF() {
    
    Token token = { 0 };

    token.tipoToken = ERROR;
    token.valor.literal = -1;
    token.lexema[0] = 'E';
    token.lexema[1] = 'O';
    token.lexema[2] = 'F';

    return token;
}

Token getNextToken(){

    char c = getchar();
    
    // se ignoran los tabs, espacios y salto de lineas
    while(c == ' ' || c == '\t'|| c == '\n' || c == '\r')
        c = getchar();

    if(c == EOF){
        return TokenEOF();
    }
    int a['a'] = {0};

    if(esCaracter(c))
        return TokenIdentificador(c);
    if(esNumero(c) || c == '\'')
        return TokenLiteral(c);
    return TokenRestoDeCasos(c);
} 

static const char* tipoTokenAString(TipoToken t) {
    switch (t) {
        case ERROR: return "ERROR";
        case IDENTIFICADOR: return "IDENTIFICADOR";
        case LITERAL: return "LITERAL";

        case AUTO: return "AUTO";
        case BOOL: return "BOOL";
        case BREAK: return "BREAK";
        case CASE: return "CASE";
        case CHAR: return "CHAR";
        case CONST: return "CONST";
        case CONTINUE: return "CONTINUE";
        case DEFAULT: return "DEFAULT";
        case DO: return "DO";
        case DOUBLE: return "DOUBLE";
        case ELSE: return "ELSE";
        case ENUM: return "ENUM";
        case EXTERN: return "EXTERN";
        case FLOAT: return "FLOAT";
        case FOR: return "FOR";
        case GOTO: return "GOTO";
        case IF: return "IF";
        case INT: return "INT";
        case INLINE: return "INLINE";
        case LONG: return "LONG";
        case RETURN: return "RETURN";
        case SHORT: return "SHORT";
        case SIGNED: return "SIGNED";
        case SIZEOF: return "SIZEOF";
        case STATIC: return "STATIC";
        case STRUCT: return "STRUCT";
        case SWITCH: return "SWITCH";
        case TYPEDEF: return "TYPEDEF";
        case UNION: return "UNION";
        case UNSIGNED: return "UNSIGNED";
        case VOID: return "VOID";
        case WHILE: return "WHILE";

        case PARENTESIS: return "PARENTESIS";
        case PARENTESIS_IZQ: return "PARENTESIS_IZQ";
        case PARENTESIS_DER: return "PARENTESIS_DER";
        case CORCHETE_IZQ: return "CORCHETE_IZQ";
        case CORCHETE_DER: return "CORCHETE_DER";
        case SUMA: return "SUMA";
        case RESTA: return "RESTA";
        case ASTERISCO: return "ASTERISCO";
        case DIVISION: return "DIVISION";
        case LLAVE_IZQ: return "LLAVE_IZQ";
        case LLAVE_DER: return "LLAVE_DER";
        case MAYOR: return "MAYOR";
        case MENOR: return "MENOR";
        case ASIGNACION: return "ASIGNACION";
        case CENTINELA: return "CENTINELA";

        default: return "TOKEN_DESCONOCIDO";
    }
}

void printToken(Token token) {
    printf("(%s, ", tipoTokenAString(token.tipoToken));

    switch(token.tipoToken){
    case LITERAL:
    case ERROR:
        printf("%lld", token.valor.literal);
        break;
    case PARENTESIS:
    case IDENTIFICADOR:
        printf("%s", token.valor.texto);
        break;
    default:
        if(esTipoKeyword(token.lexema))
            printf("%s", token.valor.texto);
        else
            printf("%c", token.valor.literal);
        break;
    }
    
    printf(", %s ) ", token.lexema);
    if(token.tipoToken == CENTINELA)
        putchar('\n');
        }
