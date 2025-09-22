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