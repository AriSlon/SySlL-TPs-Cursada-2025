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

## TP 04 Scanner & Parser de Declaraciones en C


### Objetivo

- Construir un scanner (analizador lexico) capaz de detectar y categorizar correctamente los tokens relevantes en declaraciones simples del lenguaje C.
- Construir un parser (analizador sintactico) capaz de tomar los Tokens provistos por el Scanner y verificar si siguen las reglas de la gramática del lenguaje.
- El scanner trabaja sobre el nivel lexico, identificando y separando los lexemas/tokens necesarios para el analisis posterior.
- El parser trabaja sobre el nivel sintactico, analizando la estructura de los tokens para ver si cumplen con la especificacion.  

### Tokens que reconoce el Scanner

- **Identificadores**: Secuencias que comienzan con letra o `_` seguidas de letras, digitos o `_` (ej.: `a`, `soy_identificador123`, `interior`, etc...).  
- **Literal Numerico**: numeros enteros (`26`, `9`, `25`, ...) y caracteres (`'a'`, `'B'`, `'/'`, ...).  
- **Palabra reservada**: palabras con un uso y significado reservado (`int`, `for`, `char`).
- **Operadores**: simbolos de punteros, aritméticos-lógicos, de paréntesis y listas (`*`, `+`, `>`, `[`, `]`, `(`, `)`).

### Especificacion scanner

#### Lenguaje natural

La idea general del algoritmo consiste en un estado inicial por el cual, dependiendo del caracter que se lee, se van derivando los diferentes lexemas a cada estado.
A nivel codigo, esta derivacion se realiza a travez de una cadena de ifs dentro de la funcion getNextToken().

#### Automata

Diseñamos la maquina de estados de forma teorica, hicimos el digrafo de los estados con sus respectivas transiciones y especificamos la maquina.
Definimos el automata mediante la 5-upla:

Q = 
```
{
  Fuera de token, Token EOF, Identificador, Fin identificador,  
  Palabra reservada, Literal numerico, Operador, Parentesis, Error
}
```

$\Sigma_I$ =

```
{
  ' ', \t, \n, \r, EOF,  
  a, b, c, d, e, f, g, h, i, j, k, l, m, n, ñ, o, p, q, r, s, t, u, v, w, x, y, z,  
  A, B, C, D, E, F, G, H, I, J, K, L, M, N, Ñ, O, P, Q, R, S, T, U, V, W, X, Y, Z,  
  0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0,
  (, ), [, ], +, -, *, /, {, }, >, <, =, ;, _,
  false, true  <- pra el caso "esTipoKeyword()"
}
```


$\Sigma_O$ = 
```
{
  getchar(),
  esTipoKeyword(),
  ungetc(c, stdin),
  
  crearTokenEOF(),
  crearTokenOperador(),
  crearTokenLiteral(),
  crearTokenError(),
  crearTokenIdentificador(),
  crearTokenKeyword(),
  crearTokenParentesis(),
  crearTokenParIzq(),
  crearTokenError()
}
```

$Q_0 \in Q$ = {fueraToken}
$F \in Q$ = {EOF}

δ: Q × $\Sigma_I$ → Q es la función de transición (tabla 1)  
λ: Q × $\Sigma_I$ → Σ₀ es la función de salida (tabla 2)  
δ₀: Q → Σ₀ → es la función de entrada (tabla 3)  

---

##### Tabla 1: Transiciones δ: Q × Σ → Q (estado siguiente)

|                    | [ \t\n\r]         | [EOF]     | [A-Za-z_]     | [0-9']           | [()\[\]\+\-\*\/\{\}><=;] | ε                 | [a-zA-Z0-9_]  | false          | true              | [0-9]            | .^'              | (          | )              |
|--------------------|-------------------|-----------|---------------|------------------|--------------------------|-------------------|---------------|----------------|-------------------|------------------|------------------|------------|----------------|
| Fuera de token     | Fuera de token    | Token EOF | Identificador | Literal numerico | Operador                 | Error             | -             | -              | -                 | -                | -                | -          | -              |
| Identificador      | -                 | -         | -             | -                | -                        | Fin identificador | Identificador | -              | -                 | -                | -                | -          | -              |
| Fin identificador  | -                 | -         | -             | -                | -                        | -                 | -             | Fuera de token | Palabra reservada | -                | -                | -          | -              |
| Palabra reservada  | -                 | -         | -             | -                | -                        | Fuera de token    | -             | -              | -                 | -                | -                | -          | -              |
| Literal numerico   | -                 | -         | -             | -                | -                        | Fuera de token    | -             | -              | -                 | Literal numerico | Literal numerico | -          | -              |
| Operador           | -                 | -         | -             | -                | -                        | Fuera de token    | -             | -              | -                 | -                | -                | Parentesis | -              |
| Parentesis         | -                 | -         | -             | -                | -                        | Fuera de token    | -             | -              | -                 | -                | -                | -          | Fuera de token |
| Error              | -                 | -         | -             | -                | -                        | Fuera de token    | -             | -              | -                 | -                | -                | -          | -              |
| Token EOF          | -                 | -         | -             | -                | -                        | -                 | -             | -              | -                 | -                | -                | -          | -              |

##### Tabla 2: Acciones λ: Q × Σ → Σ₀

|                    | [ \t\n\r]         | [EOF]     | [A-Za-z_]     | [0-9']           | [()\[\]\+\-\*\/\{\}><=;] | ε                 | [a-zA-Z0-9_]  | false          | true              | [0-9]            | .^'              | (          | )              |
|--------------------|-------------------|-----------|---------------|------------------|-------------------------|-------------------|---------------|----------------|-------------------|------------------|------------------|------------|----------------|
| Fuera de token     | ε                 | ε         | ε             | ε                | ε                       | ε                 | -             | -              | -                 | -                | -                | -          | -              |
| Identificador      | -                 | -         | -             | -                | -                       | ungetc(c, stdin), | getchar()     | -              | -                 | -                | -                | -          | -              |
| Fin identificador  | -                 | -         | -             | -                | -                       | -                 | -             | crearTokenIdentificador() | crearTokenKeyword() | -                | -                | -          | -              |
| Palabra reservada  | -                 | -         | -             | -                | -                       | ε                 | -             | -              | -                 | -                | -                | -          | -              |
| Literal numerico   | -                 | -         | -             | -                | -                       | ungetc(c, stdin)  | -             | -              | -                 | ε | ε | -          | -              |
| Operador           | -                 | -         | -             | -                | -                       | ungetc(c, stdin), crearTokenOperador()    | -             | -              | -                 | -                | -                | ε | -              |
| Parentesis         | -                 | -         | -             | -                | -                       | ungetc(c, stdin), crearTokenParIzq()    | -             | -              | -                 | -                | -                | -          | crearTokenParentesis() |
| Error              | -                 | -         | -             | -                | -                       | crearTokenError()    | -             | -              | -                 | -                | -                | -          | -              |
| Token EOF          | -                 | -         | -             | -                | -                       | -                 | -             | -              | -                 | -                | -                | -          | -              |

---

#### RegEx

| Regex                      | Explicación                                                                 |
|----------------------------|------------------------------------------------------------------------------|
| `[ \t\n\r]`                | Detecta caracteres de espacio, tabulador, salto de línea y retorno de carro. |
| `[A-Za-z_]`                | Detecta cualquier letra mayúscula, minúscula o guion bajo.                   |
| `[0-9']`                   | Detecta un dígito del 0 al 9 o el carácter apóstrofe `'`.                    |
| `[()\[\]\+\-\*\/\{\}><=;]` | Detecta cualquiera de estos operadores o símbolos: ()[]{}+-*/><=;            |
| `[a-zA-Z0-9_]`             | Detecta letras, dígitos o guion bajo (carácter típico de identificadores).   |
| `[0-9]`                    | Detecta cualquier dígito del 0 al 9.                                         |
| `.^'`                      | Detecta cualquier caracter seguido de un apostrofe                           |
| `(`                        | Detecta el carácter literal `(`.                                             |
| `)`                        | Detecta el carácter literal `)`.                                             |

### Especificacion parser

#### Lenguaje natural

Para realizar el trabajo nos basamos en el libro `“El Lenguaje de Programación C, 2da Edición” [K&R1988]`, 
el cual mediante BNF define las estructuras sintacticas permitidas utilizando recursividad.  

#### BNF utilizado

```
ut:
  declaracion
  ut declaracion

declaracion:
  name dcl ;

dcl:
  optional *'s direct_dcl

direct_dcl:
  name
  (dcl)
  direct_dcl()
  direct_dcl[optional size]
```

como se puede observar en casi todos los casos el BNF es recursivo

### Contenido de Archivos

- **scanner.c** -> Funcionalidades del analizador lexico.
- **token.h** -> Tipos de token que reconoce el scanner, estructura Token y prototipo de funciones compartidas.
- **parser.c** -> Funcionalidades del analizador sintactico.
- **main.c** -> Codigo que da inicio al flujo del sistema.
- **ejemplo.c** -> Codigo de testeo para probar las funcionaliudades del programa.
- **Makefile** -> Compilacion y Automatizacion de procesos.
- **automata.gv** -> Codigo del diagrama del automata finito.
- 
### Especificacion Makefile

En nuestra implementacion utilizamos un Makefile que automatiza los procesos.

#### Comandos

- `all`compila el scanner
- `clean` limpia todos los archivos .o de la carpeta
- `run` ejecuta el scanner con el codigo de ejemplo y guarda el resultado en res.c
- `automata` en caso de tener dot, crea una imagen .svg del automata realizado y la guarda en grafico.svg

## Resultado
El contenido de res.c que contiene nuestra implementacion de un descriptor de declaraciones nos queda de la siguiente manera:

```
int f();
// f: funcion que retorna puntero a int

int (pf)();
// pf: puntero a funcion que retorna int

void comp();
// comp: funcion que retorna puntero a void

void (comp)();
// comp: puntero a funcion que retorna void

char *argv;
// argv: puntero a puntero a char

int (daytab)[13];
// daytab: puntero a arreglo de 13 int

int daytab[13];
// daytab: arreglo de 13 punteros a int

char ((x())[])();
// x: funcion que retorna puntero a arreglo de punteros a funciones que retornan char

char ((*x[3])())[5];
// x: arreglo de 3 punteros a funciones que retornan punteros a arreglos de 5 char
```

## Conclusiones:

Con este trabajo pudimos comprender en mayor profundidad el funcionamiento interno de un compilador, especialmente en lo referido al análisis léxico y sintáctico.
La implementación del scanner nos permitió entender de manera concreta cómo se lleva a cabo la tokenización, para lo cual diseñamos nuestra propia estructura de Token, que fue evolucionando a lo largo del desarrollo hasta llegar a una versión más robusta y adecuada a nuestras necesidades.
Por su parte, el desarrollo del parser nos ayudó a visualizar cómo se construye el árbol de derivación de las declaraciones y cómo se van aplicando las reglas gramaticales durante el análisis sintáctico. 
Para esta parte tomamos como referencia el capítulo 5.12 del libro El Lenguaje de Programación C de Kernighan y Ritchie (sobre “declaraciones complicadas”), adaptándolo a nuestra propia estructura de token y a los requisitos del trabajo práctico.

