#include <stdio.h>

void INICIO(int* caracter);
void FIN();
void FUERA(int* caracter);

    // relaciondos a texto
void STRING(int* caracter);
void CARACTER(int* caracter);
void SECUENCIA_ESCAPE_CARACTER(int* caracter);
void SECUENCIA_ESCAPE_STRING(int* caracter);
    
    // relacionados a comentarios
void POSIBLE_COMENTARIO(int* caracter);
void COMENTARIO_MULTILINEA(int* caracter);
void COMENTARIO_UNA_LINEA(int* caracter);
void POSIBLE_CIERRE_MULTILINEA(int* caracter);




int main(){
    int caracter;
    INICIO(&caracter);  // pasando la variable por puntero reducimos el uso del heap
    
    return 0;
}

void INICIO(int* caracter){
    switch(*caracter = getchar()){
        case EOF:
            FIN();
            return;
        case '/':
            POSIBLE_COMENTARIO(caracter);
            return;
        case '\"':
            putchar(*caracter);
            STRING(caracter);
            return;
        case '\'':
            putchar(*caracter);
            CARACTER(caracter);
            return;
        default:
            putchar(*caracter);
            FUERA(caracter);
            return;
        }
}


void FIN(){
    return;
}



void FUERA(int* caracter){
    switch(*caracter = getchar()){
        case EOF:
            FIN();
            return;
        case '/':
            POSIBLE_COMENTARIO(caracter);
            return;
        case '\"':
            putchar(*caracter);
            STRING(caracter);
            return;
        case '\'':
            putchar(*caracter);
            CARACTER(caracter);
            return;
        default:
            putchar(*caracter);
            FUERA(caracter);
            return;
    }
}

void STRING(int* caracter){
    switch(*caracter = getchar()){
        case '\"':
            putchar(*caracter);
            FUERA(caracter);
            return;
        case '\\':
            putchar(*caracter);
            SECUENCIA_ESCAPE_STRING(caracter);
            return;
        default:
            putchar(*caracter);
            STRING(caracter);
            return;
    }
}

void CARACTER(int* caracter){
    switch(*caracter = getchar()){
        case '\'':
            putchar(*caracter);
            FUERA(caracter);
            return;
        case '\\':
            putchar(*caracter);
            SECUENCIA_ESCAPE_CARACTER(caracter);
            return;
        default:
            putchar(*caracter);
            CARACTER(caracter);
            return;
    }
}

void SECUENCIA_ESCAPE_CARACTER(int* caracter){
    *caracter = getchar();
    putchar(*caracter);
    CARACTER(caracter);
    return;
}

void SECUENCIA_ESCAPE_STRING(int* caracter){
    *caracter = getchar();
    putchar(*caracter);
    STRING(caracter);
    return;
}
    
void POSIBLE_COMENTARIO(int* caracter){
    switch(*caracter = getchar()){
        case '/':
            putchar('\n');
            COMENTARIO_UNA_LINEA(caracter);
            return;
        case '*':
            putchar(' ');
            COMENTARIO_MULTILINEA(caracter);
            return;
        default:
            putchar('/');
            putchar(*caracter);
            FUERA(caracter);
            return;
    }
}

void COMENTARIO_UNA_LINEA(int* caracter){
    switch(*caracter = getchar()){
        case '\n':
            FUERA(caracter);
            return;
        case EOF:
            FIN(caracter);
            return;
        default:
            COMENTARIO_UNA_LINEA(caracter);
            return;
    }
}

void COMENTARIO_MULTILINEA(int* caracter){
    switch(*caracter = getchar()){
        case '*':
            POSIBLE_CIERRE_MULTILINEA(caracter);
            return;
        default:
            COMENTARIO_MULTILINEA(caracter);
            return;
    }
}

void POSIBLE_CIERRE_MULTILINEA(int* caracter){
    switch(*caracter = getchar()){
        case '/':
            FUERA(caracter);
            return;
        default:
            COMENTARIO_MULTILINEA(caracter);
            return;
    }
}