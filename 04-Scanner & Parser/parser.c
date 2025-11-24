#include "token.h"

// Variable global para evitar pasar tokens en las funciones
static Token token;
// String con la descripcion de la declaracion
static char buffer_salida[2048] = { 0 };
// String para almacenar el nombre del identificador (cuando se cambia el token se pierde el del identificador)
static char nombreIdentificador[64];
//flag para cuando es una lista 
static bool plural = 0; 

// 
static const char *tipodeDato[] = {
    "auto", "bool", "char", "double", "float", 
    "int", "long", "short", "unsigned", "void"
};
const int cantidadTipodeDato = sizeof(tipodeDato) / sizeof(tipodeDato[0]);

// Declaraciones de las funciones para poder utilizarlas

void ut();
static void declaracion();
static void dcl();
static void direct_dcl();

static inline void proximoToken() {
    token = getNextToken();
    
    if(token.tipoToken == ERROR) 
        return;
    else
        printf("%s", token.lexema);
}

static void declaracion() {
    proximoToken();

    plural = 0;
    buffer_salida[0] = 0;
    nombreIdentificador[0] = 0;
    
    if(token.tipoToken == ERROR && token.valor.literal == -1)
        return;

    if (token.tipoToken != IDENTIFICADOR) {
        bool esTipodeDato = 0;
        for (int i = 0; i < cantidadTipodeDato; i++) 
            if(strcmp(token.lexema, tipodeDato[i]) == 0)            
                esTipodeDato = 1;
        if(!esTipodeDato){
            printf("\nError: %s no es un tipo de dato\n", token.lexema);
            return;
        }
    }

    char tipoDato[64];
    strcpy(tipoDato, token.lexema);

    dcl();

    if(token.tipoToken == CENTINELA)
        printf("\n// %s: %s%s\n", nombreIdentificador, buffer_salida, tipoDato);
    else 
        printf("\nError: estructura sintactica no reconocida por el parser\n");
}


static void dcl() {
    proximoToken();
    
    // optional *'s
    int punteros = 0;
    while (token.tipoToken == ASTERISCO) {
        punteros++;
        proximoToken();
    }

    // direct_dcl
    direct_dcl();

    // impresión de "puntero a"
    while(punteros-- > 0)
        strcat(buffer_salida, "puntero a ");
}


static void direct_dcl() {
    // (dcl)
    if (token.tipoToken == PARENTESIS_IZQ) {
        dcl();
        if (token.tipoToken != PARENTESIS_DER) {
            printf("\nError: se esperaba ')'\n");
            return;
        }
    }

    // name
    if(token.tipoToken == IDENTIFICADOR)
        strcpy(nombreIdentificador, token.lexema);
    if( strlen(nombreIdentificador) == 0 )
        return;
    
    proximoToken();

    while (token.tipoToken != ERROR) {
        switch (token.tipoToken){
        // direct_dcl()
        case PARENTESIS:
            strcat(buffer_salida, "funcion que retorna ");
            break;
        // direct_dcl[optional size]
        case CORCHETE_IZQ:
            char buffer[64];
            proximoToken();
            if(token.tipoToken == LITERAL){
                sprintf(buffer, "arreglo de %ld ", token.valor.literal);
                proximoToken();  
            } else if(token.tipoToken == CORCHETE_DER)
                sprintf(buffer, "arreglo de ");
            if(token.tipoToken != CORCHETE_DER){
                printf("\nError: se esperaba ']'\n");
                return;
            }
            strcat(buffer_salida, buffer);
            break;
        default:
            return;
        }
        proximoToken();
    }
}

//transformamos la recursividad en un loop para evitar un stack overflow
void ut(){
    token.tipoToken = IDENTIFICADOR; // distinto de error ya que viene asi por el { 0 }
    for(; token.tipoToken != ERROR; declaracion())
        putchar('\n');
    
    //el parser funciona hasta que haya un error
}
