#include "contrato.h"

bool esNumero(int c) {
    return c >= '0' && c <= '9';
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


bool esCaracter(int c) {
    bool may = c >= 'A' && c <= 'Z';
    bool min = c >= 'a' && c <= 'z';
    return may || min || c == '_';
}

bool esResevada(char* string) {
    const char *reservadas[] = {
        "auto", "break", "case", "char", "const", "continue", "default",
        "do", "double", "else", "enum", "extern", "float", "for", "goto",
        "if", "inline", "int", "long", "register", "restrict", "return",
        "short", "signed", "sizeof", "static", "struct", "switch", "typedef",
        "union", "unsigned", "void", "volatile", "while", "_Alignas", "_Alignof",
        "_Atomic", "_Bool", "_Complex", "_Generic", "_Imaginary", "_Noreturn",
        "_Static_assert", "_Thread_local"
    };
    int total = sizeof(reservadas) / sizeof(reservadas[0]);

    for (int i = 0; i < total; i++) 
        if (strcmp(string, reservadas[i]) == 0)
            return 1;
    
    return 0;
}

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
    char* string = malloc(2);
    string[0] = c;
    string[1] = 0;
    
    int extra = getchar();
    if(extra == '=') {
        string = realloc(string, 3);
        string[1] = '=';
        string[2] = 0;
    } else
        ungetc(extra, stdin);

    return string;
}