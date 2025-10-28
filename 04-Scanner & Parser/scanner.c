#include "contrato.h"

static const char *palabrasReservadas[] = {
    "auto", "break", "case", "char", "const", "continue", "default",
    "do", "double", "else", "enum", "extern", "float", "for", "goto",
    "if", "inline", "int", "long", "register", "restrict", "return",
    "short", "signed", "sizeof", "static", "struct", "switch", "typedef",
    "union", "unsigned", "void", "volatile", "while", "_Alignas", "_Alignof",
    "_Atomic", "_Bool", "_Complex", "_Generic", "_Imaginary", "_Noreturn",
    "_Static_assert", "_Thread_local"
};
static const int palabrasReservadasTotales = sizeof(palabrasReservadas) / sizeof(palabrasReservadas[0]);


bool esNumero(int c) {
    return c >= '0' && c <= '9';
}

bool esCaracter(int c) {
    bool may = c >= 'A' && c <= 'Z';
    bool min = c >= 'a' && c <= 'z';
    return may || min || c == '_';
}

bool esFlotante(){
    int c = getchar();

    if(esNumero(c)){
        bool res = esFlotante();
        ungetc(c, stdin);
        return res;
    }

    ungetc(c, stdin);
    if(c == '.')
        return 1;
    return 0;
}


bool esResevada(char* string) {
    for (int i = 0; i < palabrasReservadasTotales; i++) 
        if (strcmp(string, palabrasReservadas[i]) == 0)
            return 1;
    return 0;
}

bool esOperador(int c) {
    switch (c)
    {
    case '+':
    case '/':
    case '*':
    case '.':
    case '!':
    case '>':
    case '<':
    case '(':
    case ')':
    case '[':
    case ']':
        return 1;
    default:
        return 0;
    }
};

char* obtenerString() {
    char* string = {'\0'};
    int c = 0, last = 0, len = 1;
    while ((c = getchar()) != '"' || last == '\\'){
        string = realloc(string, (++len));
        string[len-2] = c;
        last = c;
    }
    string[len-1] = 0;

    return string;
}

char* obtenerIdentificador(int c) {
    char* string = {'\0'};
    int len = 1;
    for(; esNumero(c) || esCaracter(c);){
        string = realloc(string, (++len));
        string[len-2] = c;
        c = getchar();
    }
    string[len-1] = 0;
    ungetc(c, stdin);
    return string;
}

char* obtenerComparador(int c) {
    char* string = calloc(3, 1);
    string[0] = c;
    
    int extra = getchar();
    if(extra == '=') 
        string[1] = '=';
    else
        ungetc(extra, stdin);

    return string;
}