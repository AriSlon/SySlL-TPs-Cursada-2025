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
- **Literal Numerico**: numeros enteros (`26`, `9`, `25`, ...), numeros flotantes (`26.0`, `6.8`, `11.2`, ...) y caracteres (`'a'`, `'B'`, `'/'`, ...).  
- **Cadena Literal**: conjunto de caracteres entre `"` (`"asda"`, `"adf"`, ...).  
- **Palabra reservada**: palabras con un uso y significado reservado (`int`, `for`, `char`).
- **Operadores**: simbolos de punteros, aritméticos-lógicos, de paréntesis y listas (`*`, `+`, `>`, `[`, `]`, `(`, `)`).  
- **Asignacion**: caracter de asignacion (`=`)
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

Q = { 
    fueraToken,
    identificador, 
    finIdentificador, 
    reservada, 
    cadenaLiteral, 
    escape, 
    numero, 
    igual, 
    asignacion, 
    operador, 
    puntuacion, 
    eof 
}

$\Sigma_I$ = { 
    EOF, 
    [ \\t\\n], 
    [A-Za-z_],
    [A-Za-z0-9_],
    [^A-Za-z0-9_],
    `compare()=true`,
    `compare()=false`,
    ε,
    ["],
    [\\],
    ^([-']?[0-9]+)$,
    [=],
    [^=],
    [(){}[]+*/%<>!&|^],
    [;,.:?] 
} 

$\Sigma_O$ = {
    getchar(),
    ungetc(char, stdin),
    crearToken(KEYWORD),
    crearToken(LITERAL),
    crearToken(ASIGNACION),
    crearToken(OPERADOR),
    crearToken(PUNCT),
    crearToken(IDENTIFICADOR),
    crearToken(CADENA)
}

$Q_0 \in Q$ = {fueraToken}

$F \in Q$ = {eof}

δ: Q × $\Sigma_I$ → Q es la función de transición (tabla 1)  
λ: Q × $\Sigma_I$ → Σ₀ es la función de salida (tabla 2)  
δ₀: Q → Σ₀ → es lafunción de entrada (tabla 3)  

---

## Tabla 1: Transiciones δ: Q × Σ → Q (estado siguiente)

| Estado | EOF| [ \\t\\n]| [A-Za-z_] | [A-Za-z0-9_] | [^A-Za-z0-9_] | `compare()=true` | `compare()=false` | ε | ["] | [\\] | ^([-']?[0-9]+)$ | [=] | [^=] | [(){}[]+*/%<>!&\|^] | [;,.:?] |
|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|
|fueraToken|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
|identificador|-|-|-|identificador|finIdentificador|-|-|-|-|-|-|-|-|-|-|
|finIdentificador|-|-|-|-|-|reservada|fueraToken|-|-|-|-|-|-|-|-|
|reservada|-|-|-|-|-|-|-|fueraToken|-|-|-|-|-|-|-|
|cadenaLiteral|-|-|-|-|-|-|-|-|fueraToken|escape|-|-|-|-|-|
|escape|-|-|-|-|-|-|-|cadenaLiteral|-|-|-|-|-|-|-|
|numero|-|-|-|-|-|-|-|fueraToken|-|-|-|-|-|-|-|
|igual |-|-|-|-|-|-|-|-|-|-|-|operador|asignacion|-|-|
|asignacion|-|-|-|-|-|-|-|fueraToken|-|-|-|-|-|-|-|
|operador|-|-|-|-|-|-|-|fueraToken|-|-|-|-|-|-|-|
|puntuacion|-|-|-|-|-|-|-|fueraToken|-|-|-|-|-|-|-|
|eof|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|


---

## Tabla 2: Acciones λ: Q × Σ → Σ₀

| Estado | EOF| [ \\t\\n]| [A-Za-z_] | [A-Za-z0-9_] | [^A-Za-z0-9_] | `compare()=true` | `compare()=false` | ε | ["] | [\\] | ^([-']?[0-9]+)$ | [=] | [^=] | [(){}[]+*/%<>!&\|^] | [;,.:?] |
|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|:------|
|fueraToken|eof|fueraToken|identificador|-|-|-|-|-|cadenaLiteral|-|numero|igual|-|operador|puntuacion|
|identificador|-|-|-|-|ungetc(char, stdin)|-|-|-|-|-|-|-|-|-|-|
|finIdentificador|-|-|-|-|-|-|crearToken(IDENTIFICADOR)|-|-|-|-|-|-|-|-|
|reservada|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
|cadenaLiteral|-|-|-|-|-|-|-|-|crearToken(CADENA)|-|-|-|-|-|-|
|escape|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
|numero|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
|igual |-|-|-|-|-|-|-|-|-|-|-|-|ungetc(char, stdin)|-|-|
|asignacion|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
|operador|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
|puntuacion|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
|eof|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|
---

## Tabla 3: Entradas δ₀: Q → Σ₀

| Estado | Acción de entrada |
|:--------|:------------------|
|fueraToken|getchar()|
|identificador|getchar()|
|finIdentificador|-|
|reservada|crearToken(KEYWORD)|
|cadenaLiteral|getchar()|
|escape|getchar()|
|numero|crearToken(LITERAL)|
|igual|getchar()|
|asignacion|crearToken(ASIGNACION)|
|operador|crearToken(OPERADOR)|
|puntuacion|crearToken(PUNCT)|
|eof|-|

#### RegEx

Un Lenguaje Regular por cada categoria de Token
|Regex| Significado resumido|
|:----|:-------------|
| `[ \t\n]`| Espacio, tabulación o salto de línea.|
| `[A-Za-z_]`| Cualquier letra (mayúscula o minúscula) o guion bajo — inicio de identificador.|
| `[A-Za-z0-9_]`| Letras, dígitos o guion bajo — cuerpo de un identificador.|
| `[^A-Za-z0-9_]` | Cualquier carácter que no sea letra, dígito ni guion bajo — delimita fin de identificador. |
| `["]` | Comilla doble (`"`) — inicio o fin de una cadena literal.|
| `[\\]`| Barra invertida (`\`) — indica secuencia de escape dentro de cadenas.|
| `[-']?[0-9]+`| Número entero con signo opcional `-` **o** apóstrofe `'` al inicio (pero no ambos).|
| `[=]`| Signo igual — puede ser asignación o parte de un operador `==`.|
| `[^=]` | Cualquier carácter que **no** sea `=` — usado para distinguir `=` de `==`.|
| `[(){}[]+*/%<>!& \| ^]`| Paréntesis, llaves, corchetes u operadores aritméticos/lógicos.|
| `[;,.:?]` | Símbolos de puntuación comunes.|
## Parte 2 - Parser

## Enunciado
### Objetivo

Construir un parser (analizador sintactico) capaz de tomar los Tokens provistos por el Scanner y verificar si siguen las reglas de la gramática del lenguaje.
El scanner trabaja sobre el nivel sintactico, asegurando una correcta estructura.

## Resolucion
### Archivos Principales
- **Comentador.c** -> Funciones vinculadas a la funcionalidad propia del parser  

(Todos los demas archivos fueron modificados para aceptar de mejor manera la nueva consigna, pero la idea general del tp anterior sigue intacta)

### Funciones base 
El algoritmo utilizado es el presentado en el libro de Kernighan y Ritchie (K&R) en el capítulo sobre gramática de declaraciones en C.

- declaracion:
    - name dcl
- dcl:
    - optional *'s direct-dcl
- direct-dcl:
    - name
    - (dcl)
    - direct-dcl()
    - direct-dcl[optional size]

### Implementacion

implementamos una solucion que usa recursividad en base al BNF de las clases.
- **declaracion** -> Función principal que inicia el proceso de parseo de una declaración completa.
- **dcl** -> Analiza la parte de una declaración que puede incluir uno o varios * (punteros) seguidos de una declaración directa.
- **direct_dcl** -> Analiza la forma base de una declaración (identificadores, funciones o arreglos).

Y trabajamos con una lista que tiene almacenada todos los tokens de la declaracion y un valor que indica la cantidad de tokens totales, en base a eso vamos separando la declaracion en partes, indicandole a la funcion cual es su base y su tope.  
por ejemplo en `char (*(*x())[])();` realiza

```
char (*(*x())[])(); separa el nombre del tipo de dato y el punto y coma del resto
     (*(*x())[])()  detecta que tiene una llamada a funcion por lo que la separa y analiza que es la funcion
     (*(*x())[])    dentro de "la funcion" hay paréntesis por lo que sabe que lo que hay dentro es un dcl
      *(*x())[]     detecta que hay 1 * y el resto es un direct-dcl
       (*x())[]     detecta que tiene unos corchete de lista por lo que los separa
       (*x())       hay paréntesis en "la lista" por lo que sabe que lo que hay dentro es un dcl
        *x()        detecta que hay 1 * y el resto es un direct-dcl
         x()        detecta que tiene una llamada a funcion por lo que la separa y analiza que es la funcion
         x          solamente hay un identificador por lo que termino
```
con cada corte se llama ya sea a `dcl` o `direct_dcl` indicandole cual es el `piso` y `techo` de lo que puede ver de la lista (de esta manera solo se leen los tokens 1 vez). para posteriormente insertar texto en un buffer que sirve como explicacion de la declaracion que al finalizar se imprime por `stdout`

además implementamos un detector de errores, como puede ser falta de uno de los dos pares de `(paréntesis)` o `[corchetes]`, el tipo de dato (`int`, `char`, ...), el identificador (ej: `void (*)();`), y el centinela `;`. por lo que escribe `//ERROR: [causa del error]` 

### Make
En el make definimos 3 funciones, las cuales son  
`run`: se encarga de compilar la implementacion del Scanner.  
`clean`:     elimina el ejecutable y el grafico.  
`automata`:  se ejecuta la funcion de dot que grafica el autómata creado en un archivo .svg.  

### Test
El test del scanner proporcionado se ejecuta de forma automatica ingresando por el flujo stdin un archivo .c con lineas de codigo. Se puede realizar ejecutando `make run`.
