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

# TP 04 Scanner & Parser de Declaraciones en C

## Parte 1 - Scanner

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

### Especificacion

#### Lenguaje natural

La idea general del algoritmo consiste en un estado inicial por el cual, dependiendo del caracter que se lee, se van derivando los diferentes lexemas a cada estado.
A nivel codigo, esta derivacion se realiza en la funicon crearToken(char), con una estructura switch case y algunos condicionales if.


#### Automata

Diseñamos la maquina de estados de forma teorica, hicimos el digrafo de los estados con sus respectivas transiciones y especificamos la maquina.
Definimos el automata mediante la 5-upla:

Q = {fueraToken, identificador, finIdentificador, reservada, cadenaLiteral, escape, numero, igual, asignacion, comparacion, menos, operador, puntuacion, eof}

$\Sigma_I$ = {[A-Za-z_], [0-9],  [\"], [=],  [-], [+*/%<>!&\|^], [(){}\\[\\];,.:?], [\\], EOF, [ \t\n], Otro  } Falta completar

$\Sigma_O$ = {getchar(), isOperation(), crearToken(PUNCT), crearToken(OP), crearToken(==), crearToken(=) }

$Q_0 \in Q$ = {fueraToken}

$F \in Q$ = {eof}

δ: Q × $\Sigma_I$ → Q es la función de transición (tabla 1)  
λ: Q × $\Sigma_I$ → Σ₀ es la función de salida (tabla 2)  
δ₀: Q → Σ₀ → es lafunción de entrada (tabla 3)  

---

## Tabla 1: Transiciones δ: Q × Σ → Q (estado siguiente)

| Estado | [A-Za-z_] | [0-9] | [\"] | [=] | [-] | [+*/%<>!&\|^] | [(){}\[\];,.:?] | [\\]         |  EOF   | [ \t\n]    | Otro             |
|:--------|:-----------|:-------|:------|:-----|:-----|:--------------|:----------------|:------|:----- |:--------   |:-----------------|
| fueraToken | identificador | numero | cadenaLiteral | igual | menos | operador | puntuacion | - | eof | fueraToken | fueraToken       |
| identificador | identificador | identificador | - | - | - | - | - | - | - | -                                      | finIdentificador |
| finIdentificador | - | - | - | - | - | - | - | - | - | - | reservada / fueraToken |
| reservada | - | - | - | - | - | - | - | - | - | fueraToken | - |
| cadenaLiteral | cadenaLiteral | cadenaLiteral | fueraToken | - | - | - | - | escape | - | - | cadenaLiteral |
| escape | cadenaLiteral | cadenaLiteral | cadenaLiteral | cadenaLiteral | cadenaLiteral | cadenaLiteral | cadenaLiteral | cadenaLiteral | - | - | cadenaLiteral |
| numero | - | numero | - | - | - | - | - | - | - | - | fueraToken |
| menos | - | numero | - | - | - | operador | - | - | - | - | - |
| igual | - | - | - | comparacion | - | - | - | - | - | - | asignacion |
| comparacion | - | - | - | - | - | - | - | - | fueraToken | - | - |
| asignacion | - | - | - | - | - | - | - | - | fueraToken | - | - |
| operador | - | - | - | - | - | - | - | - | fueraToken | - | - |
| puntuacion | - | - | - | - | - | - | - | - | fueraToken | - | - |
| eof | - | - | - | - | - | - | - | - | - | - | - |

---

## Tabla 2: Acciones λ: Q × Σ → Σ₀

| Estado | [A-Za-z_] | [0-9] | [\"] | [=] | [-] | [+*/%<>!&\|^] | [(){}\[\];,.:?] | [\\] | EOF | [ \t\n] | Otro |
|:--------|:-----------|:-------|:------|:-----|:-----|:--------------|:----------------|:------|:-----|:--------|:------|
| fueraToken | getchar() | getchar() | getchar() | getchar() | getchar() | crearToken(OP) | crearToken(PUNCT) | - | - | getchar() | - |
| identificador | getchar() | getchar() | - | - | - | - | - | - | - | - | ungetc(); crearToken(IDENT) |
| finIdentificador | compare() | compare() | - | - | - | - | - | - | - | - | crearToken(KEYWORD) / crearToken(IDENT) |
| reservada | ungetc(char, stdin) | - | - | - | - | - | - | - | - | - | - |
| cadenaLiteral | getchar() | getchar() | crearToken(STRING) | - | - | - | - | getchar() | - | - | getchar() |
| escape | getchar() | getchar() | getchar() | getchar() | getchar() | getchar() | getchar() | getchar() | - | - | getchar() |
| numero | getchar() | getchar() | - | - | - | - | - | - | - | - | ungetc(); crearToken(NUM) |
| menos | isOperation() | - | - | - | - | - | - | - | - | - | - |
| igual | getchar() | - | - | getchar() | - | - | - | - | - | - | ungetc(); crearToken(=) |
| comparacion | crearToken(==) | - | - | - | - | - | - | - | - | - | - |
| asignacion | crearToken(=) | - | - | - | - | - | - | - | - | - | - |
| operador | crearToken(OP) | - | - | - | - | - | - | - | - | - | - |
| puntuacion | crearToken(PUNCT) | - | - | - | - | - | - | - | - | - | - |

---

## Tabla 3: Entradas δ₀: Q → Σ₀

| Estado | Acción de entrada |
|:--------|:------------------|
| fueraToken | getchar() |
| identificador | getchar() |
| finIdentificador | - |
| reservada | - |
| cadenaLiteral | getchar() |
| escape | getchar() |
| numero | getchar() |
| menos | isOperation() |
| igual | getchar() |
| comparacion | crearToken(==) |
| asignacion | crearToken(=) |
| operador | crearToken(OP) |
| puntuacion | crearToken(PUNCT) |
| eof | - |

#### RegEx

Un Lenguaje Regular por cada categoria de Token

##### Identificadores y palabras reservadas

[A-Za-z]([A-Za-z_]|[0-9])*

##### Literales Numericos

[0-9]([0-9])* 
o un equivalente 
[0-9]+

##### Cadenas literales

"([^"\\]|\\.)*"

##### Operadores

[+*/%<>!&|^]

##### Asignacion

=

##### Caracter de puntuación

[(){}\\[\\];,.:?]

#### BNF

## Parte 2 - Parser

## Enunciado
### Objetivo

Construir un parser (analizador sintactico) capaz de tomar los Tokens provistos por el Scanner y verificar si siguen las reglas de la gramática del lenguaje.
El scanner trabaja sobre el nivel sintactico, asegurando una correcta estructura.

## Resolucion
### Archivos Principales
- **Comentador.c** -> Funciones vinculadas a la funcionalidad propia del parser

### Funciones base 

El algoritmo utilizado es el presentado en el libro de Kernighan y Ritchie (K&R) en el capítulo sobre gramática de declaraciones en C.

- **declaracion** -> Función principal que inicia el proceso de parseo de una declaración completa.
- **dcl** -> Analiza la parte de una declaración que puede incluir uno o varios * (punteros) seguidos de una declaración directa.
- **direct_dcl** -> Analiza la forma base de una declaración (identificadores, funciones o arreglos).



### Make
En el make definimos 3 funciones, las cuales son  
`run`: se encarga de compilar la implementacion del Scanner.  
`clean`:     elimina el ejecutable y el grafico.  
`automata`:  se ejecuta la funcion de dot que grafica el autómata creado en un archivo .svg.  

### Test
El test del scanner proporcionado se ejecuta de forma automatica ingresando por el flujo stdin un archivo .c con lineas de codigo. Se puede realizar ejecutando `make run`.
