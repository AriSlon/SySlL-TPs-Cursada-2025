
# Equipo 06
## Autores
   - **Integrante 1**
     - **Nombre:** Roger
     - **Apellido:** Caceres
     - **Legajo:** 204.742-1
     - **Usuario GitHub:** roger-caceres10
       
   - **Integrante 2**
     - **Nombre:** Juan Diego
     - **Apellido:** Cony
     - **Legajo:** 220.804-0
     - **Usuario GitHub:** JuanDiegoCony
       
   - **Integrante 3**
     - **Nombre:** Francisco
     - **Apellido:** Garcia Arraya
     - **Legajo:** 220.821-0
     - **Usuario GitHub:** FGarciaAraya
       
   - **Integrante 4**
     - **Nombre:** Tomas
     - **Apellido:** Rimasa
     - **Legajo:** 222.640-6
     - **Usuario GitHub:** TomasRimasa
       
   - **Integrante 5**
     - **Nombre:** Joaquin
     - **Apellido:** Santa Cruz
     - **Legajo:** 220.878-7
     - **Usuario GitHub:** Joaquinsanta
       
   - **Integrante 6**
     - **Nombre:** Ariel
     - **Apellido:** Slonimsqui   
     - **Legajo:** 222.715-0
     - **Usuario GitHub:** AriSlon

# TP 02 Fases de la Traducción y Errores

## Enunciado
### Objetivo
 - Aplicar el uso de interfaces y módulos. 
 - Construir un programa formado por más de una unidad de traducción.
 - Comprender el proceso de traducción o Build cuando intervienen varios archivos fuente. 
 - Aplicar el uso de Makefile.

### Temas
- Makefile. 
- Archivos header (.h). 
- Funciones. 
- Pruebas unitarias. 
- assert. 
- Interfaces e Implementación. 
- Tipo de dato double.

La comparación de los tipos flotantes, como double, no es trivial ni directa debido a su representación y precisión.

### Problema
Se necesita una tabla que presente las temperaturas Celsius convertidas en Fahrenheit, y otra en el sentido opuesto

### Tareas
1. Escribir el Makefile. 
2. Escribir Conversion.h 
3. Escribir ConversionTest.c 
4. Escribir Conversion.c 
5. Escribir TablasDeConversion.c.

### Restricciones
- Las dos funciones públicas deben llamarse Celsius y Fahrenheit. 
- Utilizar assert. 
- Utilizar const o constexpr y no define. 
- Utilizar for con declaración (C99).

## Resolución
### Trabajo en sí
Realizamos las funciones de pasar de Celsius a Fahrenheit, junto a las diversas funciones de impresión de filas y tablas de los créditos extras, todo para que al ejecutar `make run` realice unas pruebas y ejecute la función `PrintTablas`.
### Impresión de tablas
Nos encargamos de modularizar y generalizar lo más posible todas las funciones de tablas para que se pueden utilizar para ambas conversiones y que posean el mismo formato, Además nos encargamos de especificar el formato de impresión de los números para que quede mas acorde a una tabla.
### Assert
Antes de correr el programa realizamos unas pruebas para asegurarnos que las conversiones son correctas, haciendo uso del `assert` para ver si de pasar de una conversión a otra y volver no varía más allá de un pequeño `épsilon =  0.00000000000005` (debido a problemas de precisión de representación de números) del valor original.
### Make
Basándonos fuertemente en lo visto en la clase y en el archivo sobre make que se encuentra en "[`Make - Automatización del Proceso de Traducción`](https://josemariasola.github.io/ssl/papers/Make.pdf)" realizamos el [`Makefile`](./Makefile)  el cual como mencionamos anteriormente ejecutando `make run` ejecuta `run` que es para crear el ejecutable y  también tenemos `make clean` para limpiar todos los archivos objeto resultantes del `make run`.
### Conclusiones 
Con este trabajo nos pudimos meter mas de lleno en el mundo de `make`, junto a los problemas que se originan de trabajar con números de precisión flotante como `float` o `double`. Además que mediante el crédito extra aprendimos sobre el enviar funciones como parámetros para una mayor modularización.
