#include "contrato.h"

Token crearToken(int c){
    switch (c){
    case '\"':
        return tokenCadena();
    case '-':
        if(isOperation())
            return tokenOperador();
        return tokenLiteral();
    case '=':
        c = getchar();
        if(c == '=')
            return tokenOperador();
        ungetc(c, stdin);
        return tokenAsignacion();
    }

    if(esIdentificador(c))
        return tokenIdentificador();
    if(esLiteral(c))
        return tokenLiteral();
    if(esOperador(c))
        return tokenOperador();


}