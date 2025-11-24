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
    palabraReservada, 
    cadenaLiteral, 
    literalNumerico, 
    operador, 
    eof,
    error
}

$\Sigma_I$ = { 
    EOF, 
    ['  ', \\t, \\n, \\r], 
    [A-Za-z_],
    [A-Za-z0-9_],
    `tipoToken==esTipoKeyword()`,
    ε,
    ["],
    [0;9],
    [(,),[,],+,-,*,/,{,},>,<,=,;]
} 

$\Sigma_O$ = {
    getchar(),
    crearTokenEOF(),
    crearTokenIdentificador(),
    crearTokenLiteral(),
    crearTokenOperador()
}

$Q_0 \in Q$ = {fueraToken}

$F \in Q$ = {eof}

δ: Q × $\Sigma_I$ → Q es la función de transición (tabla 1)  
λ: Q × $\Sigma_I$ → Σ₀ es la función de salida (tabla 2)  
δ₀: Q → Σ₀ → es la función de entrada (tabla 3)  


---

## Tabla 1: Transiciones δ: Q × Σ → Q (estado siguiente)

| Estado | EOF| ['  ', \\t, \\n, \\r]| [A-Za-z_] | [A-Za-z0-9_] | tipoToken==esTipoKeyword() |  ε |  ["] | [0;9] |   [(,),[,],+,-,*,/,{,},>,<,=,;] | 
|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|
|fueraToken|eof|fueraToken|identificador|-|-|error|cadenaLiteral|literalNumerico|operador|
|identificador|-|-|-|finIdentificador|-|-|-|-|-|
|finIdentificador|-|-|-|-|palabraReservada|fueraToken|-|-|-|
|palabraReservada|-|-|-|-|-|fueraToken|-|-|-|
|cadenaLiteral|-|-|-|-|-|-|fueraToken|-|-|
|literalNumerico|-|-|-|-|-|fueraToken|-|-|-|
|operador|-|-|-|-|-|fueraToken|-|-|-|
|eof |-|-|-|-|-|-|-|-|-|
|error|-|-|-|-|-|fueraToken|-|-|-|

## Tabla 2: Acciones λ: Q × Σ → Σ₀

| Estado | EOF| ['  ', \\t, \\n, \\r]| [A-Za-z_] | [A-Za-z0-9_] | tipoToken==esTipoKeyword() |  ε |  ["] | [0;9] |   [(,),[,],+,-,*,/,{,},>,<,=,;] | 
|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|:-----------|
|fueraToken|-|-|-|-|-|-|-|-|-|
|identificador|-|-|-|-|-|-|-|-|-|
|finIdentificador|-|-|-|-|-|-|-|-|-|
|palabraReservada|-|-|-|-|-|-|-|-|-|
|cadenaLiteral|-|-|-|-|-|-|-|-|-|
|literalNumerico|-|-|-|-|-|-|-|-|-|
|operador|-|-|-|-|-|-|-|-|-|
|eof |-|-|-|-|-|-|-|-|-|
|error|-|-|-|-|-|-|-|-|-|
---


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