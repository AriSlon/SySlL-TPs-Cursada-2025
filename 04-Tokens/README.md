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

# TP 04 Scanner Lexico de Declaraciones en C

## Enunciado
### Objetivo

Construir un scanner (analizador lexico) capaz de detectar y categorizar correctamente los tokens relevantes en declaraciones simples del lenguaje C.  
El scanner trabaja sobre el nivel lexico, identificando y separando los lexemas/tokens necesarios para el analisis posterior.

### Tokens que reconoce el Scanner

- **Identificadores**: Secuencias que comienzan con letra o `_` seguidas de letras, digitos o `_` (ej.: `a`, `soy_identificador123`, `interior`, etc...).  
- **Literal Numerico**: numeros enteros (`26`, `9`, `25`, ...).  
- **Operadores**: simbolos de punteros multiple, arreglos y funciones (`*`, `[`, `]`, `(`, `)`).  
- **Punctuators**: simbolos de puntuacion que delimitan/estructuran la declaracion (`;`).

## Resolucion
### Archivos Principales
- **Makefile** -> Compilacion y Automatizacion de procesos
- **scanner.c** -> Funciones vinculadas a la funcionalidad propia del scanner
- **token.c** -> Codigo con todo el manejo de los tokens 
- **automata.gv** -> Codigo del diagrama del automata finito
- **contrato.h** -> Archivo que une los archivos .c

### Automata

Diseñamos la maquina de estados de forma teorica, hicimos el digrafo de los estados con sus respectivas transiciones y especificamos la maquina.
Definimos el automata mediante la 5-upla:

Q = {}

$\Sigma_I$ = {} 

$\Sigma_O$ = {}, 

$Q_0 \in Q$ = {}

$F \in Q$ = {}

$\Sigma: Q \times \Sigma_I \to Q$ es la función de transiciones definida en la tabla 1

$\lambda: Q \times \Sigma_O \to \Gamma$ es la función de salida definida en la tabla 2

$\delta: Q \to \Sigma$ es la función que se ejecuta cada vez que se llega a un estado definida en la tabla 3

.
.
.

tablas y demas cosas

### Make
En el make definimos 3 funciones, las cuales son  
`run`: se encarga de compilar la implementacion del Scanner.  
`clean`:     elimina el ejecutable, archivos de resultado de benchmark y el grafico.  
`automata`:  se ejecuta la funcion de dot que grafica el autómata creado en un archivo .svg.  

### Test
El test del scanner proporcionado se ejecuta de forma automatica ingresando por el flujo stdin un archivo .c con lineas de codigo. Se puede realizar ejecutando `make run`.