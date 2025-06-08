#include "./Conversion.h"

const double conversorFarhACel = 5.0l/9.0l;
const double conversorCelAFarh = 9.0l/5.0l;

double GetFahrFromCelsius(double f){
    return conversorFarhACel * (f - 32.0l);
}

double GetCelciusFromFahr(double c){
    return (c * conversorCelAFarh) + 32.0l;
}


int main(){
    
    correrPruebas();

    const int inicio = -42;
    const int fin = 250;
    const int paso = 3;

    PrintTablas(inicio, fin, paso);

    return 0;
}