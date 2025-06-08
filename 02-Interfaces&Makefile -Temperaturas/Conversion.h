#ifndef CONVERSION_H_INCLUDED
#define CONVERSION_H_INCLUDED

#include <stdbool.h>    // se usa porque C99 no tenia reservado bool true y false
#include <assert.h>
#include <stdio.h>

void correrPruebas();

double GetFahrFromCelsius(double f);

double GetCelciusFromFahr(double c);

void PrintTablas(const long int inicio, const long int fin, const long int step);

#endif