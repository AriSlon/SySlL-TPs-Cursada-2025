#include "token.h"

// Variable global para evitar pasar tokens en las funciones
static Token token;
// String con la descripcion de la declaracion
static char buffer_salida[2048] = { 0 };
// String para almacenar el nombre del identificador (cuando se cambia el token se pierde el del identificador)
static char nombreIdentificador[64];
//flag para cuando es una lista 
static bool plural = 0; 

// Declaraciones de las funciones para poder utilizarlas

/*============================================================
   ut -> declaracion | ut decalracion
  ============================================================ */
void ut();

/*============================================================
  PARSER: declaration -> tipoDato dcl ';'
  ============================================================ */
static void declaracion();

/*============================================================
  dcl -> optional *'s dcl | direct-dcl
  ============================================================ */
static void dcl();

/*============================================================
  direct-dcl -> name | ( dcl ) | direct-dcl() | direct-dcl[size]
  ============================================================ */
static void direct_dcl();

// Funcion para saber si es uno de los tipos de datos aceptados
static inline bool esTipoDato(TipoToken tipo) {
    switch (tipo){
    case AUTO: case BOOL: case CHAR: case DOUBLE: case FLOAT: 
    case INT: case LONG: case SHORT: case SIGNED: case VOID:
        return 1;
    default:
        return 0;
    }
}

static inline void proximoToken() {
    token = getNextToken();
    
    if(token.tipoToken == ERROR) 
        return;
    if(esTipoDato(token.tipoToken))
        printf("%s ", token.lexema);
    else
        printf("%s", token.lexema);
}

//impresion de linea y limpieza de token que no van
static inline void imprimirLinea(){
    while (token.tipoToken != ERROR && token.tipoToken != CENTINELA)
        proximoToken();
}

static void declaracion() {
    proximoToken();

    // limpieza de variables usadas
    plural = 0;
    buffer_salida[0] = 0;
    nombreIdentificador[0] = 0;
    
    // se llego al fin del archivo
    if(token.tipoToken == ERROR && token.valor.literal == -1)
        return;

    // si no es un tipo de dato de c (int, double, char...) o propio
    if (token.tipoToken != IDENTIFICADOR && !esTipoDato(token.tipoToken) ) {
        imprimirLinea();
        printf("\nError: %s no es un tipo de dato\n", token.lexema);
        return;
    }

    char tipoDato[64];
    strcpy(tipoDato, token.lexema);

    dcl();

    if(token.tipoToken == CENTINELA)
            printf("\n// %s: %s%s\n", nombreIdentificador, buffer_salida, tipoDato);
    else {
        imprimirLinea();
        printf("\nError: estructura sintactica no reconocida por el parser\n");
    }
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
        if(plural)
            strcat(buffer_salida, "punteros a ");
        else
            strcat(buffer_salida, "puntero a ");
}


static void direct_dcl() {
    // (dcl)
    if (token.tipoToken == PARENTESIS_IZQ) {
        dcl();
        if (token.tipoToken != PARENTESIS_DER) {
            imprimirLinea();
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
            if(plural)
                strcat(buffer_salida, "funciones que retornan ");
            else
                strcat(buffer_salida, "funcion que retorna ");
            break;
        
        // direct_dcl[optional size]
        case CORCHETE_IZQ:
            {char buffer[64];
            proximoToken();
            if(token.tipoToken == LITERAL){
                if(plural)
                    sprintf(buffer, "arreglos de %ld ", token.valor.literal);
                else
                    sprintf(buffer, "arreglo de %ld ", token.valor.literal);
                proximoToken();  
            } else if(token.tipoToken == CORCHETE_DER)
                if(plural)    
                    sprintf(buffer, "arreglos de ");
                else
                    sprintf(buffer, "arreglo de ");

            plural = 1;
            if(token.tipoToken != CORCHETE_DER){
                imprimirLinea();
                printf("\nError: se esperaba ']'\n");
                return;
            }

            strcat(buffer_salida, buffer);}
            break;
        default:
            return;
        }
        proximoToken();
    }
}

//transformamos la recursividad en un loop para evitar un stack overflow
void ut(){
    do{
        declaracion();
        putchar('\n');
    } while (token.tipoToken != ERROR);
    //el parser funciona hasta que haya un error
}