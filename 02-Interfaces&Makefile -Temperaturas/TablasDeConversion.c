#include "./Conversion.h"

/*
Desarrolle TablasDeConversion.c para que use
funciones del estilo PrintTablas, PrintTablaCelsius,
PrintTablaFahrenheit, PrintFilas, PrintFila.
Los límites inferior y superior, y el incremento deben ser
parámetros.

Desarrollar la función PrintFilas para que sea genérica,
es decir, pueda invocarse desde PrintTablaFahrenheit
y desde PrintTablaCelsius. PrintFilas debe invocar a
PrintFila.
Considere el uso de punteros a función.
*/



void PrintFila(double primerFloat, double segundoFloat){
    printf("|---------------------------------------|\n");
    printf("|  % -16.8f | % -16.8f  |\n", primerFloat, segundoFloat);
}

void PrintFilas(double (*SegundoNum)(double) ,const long int inicio, const long int fin, const long int paso){
    for(double i = inicio; i < fin; i += paso)
        PrintFila((float)i, SegundoNum((float)i));
}

void PrintTablaFahrenheit(const long int inicio, const long int fin, const long int step){
    PrintFilas(GetFahrFromCelsius, inicio, fin, step);
}

void PrintTablaCelsius(const long int inicio, const long int fin, const long int step){
    PrintFilas(GetCelciusFromFahr, inicio, fin, step);
}

void PrintTablas(const long int inicio, const long int fin, const long int step){
    printf(" --------------------------------------- \n");
    printf("|         Tabla Celsius a Fahr          |\n");
    PrintTablaCelsius(inicio, fin, step);
    printf(" --------------------------------------- \n");

    printf("\n");

    printf(" --------------------------------------- \n");
    printf("|         Tabla Fahr a Celsius          |\n");
    PrintTablaFahrenheit(inicio, fin, step);
    printf(" --------------------------------------- \n");
}

