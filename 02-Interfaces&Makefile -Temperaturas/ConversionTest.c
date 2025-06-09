#include "./Conversion.h"

float diferencia_absoluta(double a, double b){
    if(a >= b)
        return a - b;
    return b - a;
}

bool comparador(double a, double b, double epsilon){
    double diff = diferencia_absoluta(a, b);
    if (diff <= epsilon)
        return true;
    return false;
}

double analizarCel(double num){
    return GetCelciusFromFahr(GetFahrFromCelsius(num));
}
double analizarFahr(double num){
    return GetFahrFromCelsius(GetCelciusFromFahr(num));
}

void correrPruebas(){
    
    double epsilon = 0.00000000000005l;

    assert(comparador(analizarCel(-41.8f),  -41.8f, epsilon));
    assert(comparador(analizarCel(-40.0f),  -40.0f, epsilon));
    assert(comparador(analizarCel(-22.1f),  -22.1f, epsilon));
    assert(comparador(analizarCel(0.0f),      0.0f, epsilon));
    assert(comparador(analizarCel(23.80f),  23.80f, epsilon));
    assert(comparador(analizarCel(100.0f),  100.0f, epsilon));

    assert(comparador(analizarFahr(-45.8f), -45.8f, epsilon));
    assert(comparador(analizarFahr(-39.2f), -39.2f, epsilon));
    assert(comparador(analizarFahr(  0.0f),   0.0f, epsilon));
    assert(comparador(analizarFahr(100.0f), 100.0f, epsilon));

}