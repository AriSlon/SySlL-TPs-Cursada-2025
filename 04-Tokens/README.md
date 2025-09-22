# Objetivo

Construir un scanner (analizador lexico) capaz de detectar y categorizar correctamente los tokens relevantes en declaraciones simples del lenguaje C.  
El scanner trabaja sobre el nivel lexico, identificando y separando los lexemas/tokens necesarios para el analisis posterior.

---

# Que reconoce el scanner?

- **Identificadores**: Secuencias que comienzan con letra o `_` seguidas de letras, digitos o `_` (ej.: `a`, `soy_identificador123`, `interior`, etc...).  
- **Literal Numerico**: numeros enteros (`26`, `9`, `25`, ...).  
- **Operadores**: simbolos de punteros multiple y arreglos (`*`, `[`, `]`).  
- **Punctuators**: simbolos de puntuacion que delimitan/estructuran la declaracion (punto y coma).

# Implementacion
## Archivos Principales
Makefile -> Compilacion
scanner.c -> Funciones
token.c -> Codigo con todo el manejo de los tokens 
automata.gv -> Codigo del diagrama del automata finito
contrato.h -> Archivo que une los archivos .c


