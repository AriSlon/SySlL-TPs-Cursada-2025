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

# TP 03 Máquinas de Estado — Sin Comentarios


## Enunciado
### Objetivo
  - Diseñar una máquina de estado que remueva comentarios. 
  - Implementar dos versiones. 
  - informar cual es la más eficiente mediante un benchmark.

### Restricciones
- Primero diseñar y especificar la máquina de estado y luego derivar dos
implementaciones.
- Utilizar el lenguaje dot para dibujar los digrafos.
- Incluir comentarios de una sola línea (//).
- Considerar las variantes no comunes de literales carácter y de literales cadenas que son parte del estándar de C.
- Diseñar el programa para que pueda invocarse de la siguiente manera: RemoveComments < Test.c > NoComments.c 
- Ninguna de las implementaciones debe ser la Implementación #1: estado como variable y transiciones con selección estructurada.
- Indicar para la implementación cómo se representan los estados y cómo las transiciones.
- Respetar la máquina de estado especificada, en cada implementación utilizar los mismos nombres de estado y cantidad de transiciones.
- En el caso que sea necesario, utilizar enum, y no define.
- Diseñar el archivo Makefile para que construya una, otra o ambas implementaciones, y para que ejecute las pruebas.

## Resolución
### Trabajo en sí
Diseñamos la maquina de estados de forma teorica, hicimos el digrafo de los estados con sus respectivas transiciones y especificamos la maquina.
Definimos el automata mediante la 5-upla:

Q = {inicio, fuera, string, caracter, secEscCar, secEscStr, posComent, comentMulti, comentUna, posCierre, fin}

$\Sigma_I$ = {/, ", ′, ∗, \\, EOF, otros} (Siendo otros = ASCII-{/, ", ′, ∗, \\, EOF})

$\Sigma_O$ = {get(char), put(char), put(/), put(\n), ∅}, char \in ASCII

$Q_0 \in Q$ = {inicio}

$F \in Q$ = {fin}

$\Sigma: Q \times \Sigma_I \to Q$ es la función de transiciones definida en la tabla 1

$\lambda: Q \times \Sigma_O \to \Gamma$ es la función de salida definida en la tabla 2

$\delta: Q \to \Sigma$ es la función que se ejecuta cada vez que se llega a un estado definida en la tabla 3

## Tabla 1: Transiciónes $\Sigma: Q \times \Sigma_I \to Q$ (estado siguiente)

| Estado      | ASCII - { /, ", ', EOF, *, \n, \ } | /           | "           | '           | EOF         | *           | \n          | \           |
|-------------|------------------------------------|-------------|-------------|-------------|-------------|-------------|------------ |-------------|
| inicio      | fuera                              | posComent   | string      | caracter    | fin         | fuera       | fuera       | fuera       |
| fuera       | fuera                              | posComent   | string      | caracter    | fin         | fuera       | fuera       | fuera       |
| posComent   | fuera                              | comentUna   | fuera       | fuera       | -           | comentMulti | fuera       | fuera       |
| string      | string                             | string      | fuera       | string      | -           | string      | string      | secEscStr   |
| caracter    | caracter                           | caracter    | caracter    | fuera       | -           | caracter    | caracter    | secEscCar   |
| secEscCar   | caracter                           | caracter    | caracter    | caracter    | -           | caracter    | caracter    | caracter    |
| secEscStr   | string                             | string      | string      | string      | -           | string      | string      | string      |
| comentUna   | comentUna                          | comentUna   | comentUna   | comentUna   | fin         | comentUna   | fuera       | comentUna   |
| comentMulti | comentMulti                        | comentMulti | comentMulti | comentMulti | -           | posCierre   | comentMulti | comentMulti |
| posCierre   | comentMulti                        | fuera       | comentMulti | comentMulti | -           | comentMulti | comentMulti | comentMulti |
| fin         | -                                  | -           | -           | -           | -           | -           | -           | -           |

## Tabla 2: Acciones $\lambda: Q \times \Sigma_I \to \Sigma_O$ 

| Estado      | ASCII - { /, ", ', EOF, *, \n, \ } | /          | "                 | '                 | EOF        | *          | \n                | \                 |
|-------------|------------------------------------|------------|-------------------|-------------------|------------|------------|-------------------|-------------------|
| inicio      | put(char)                          | Ø          | put(char)         | put(char)         | Ø          | put(char)  | put(char)         | put(char)         |
| fuera       | put(char)                          | Ø          | put(char)         | put(char)         | Ø          | put(char)  | put(char)         | put(char)         |
| posComent   | put(/), put(char)                  | put(\\n)   | put(/), put(char) | put(/), put(char) | -          | put( )     | put(/), put(char) | put(/), put(char) |
| string      | put(char)                          | put(char)  | put(char)         | put(char)         | -          | put(char)  | put(char)         | put(char)         |
| caracter    | put(char)                          | put(char)  | put(char)         | put(char)         | -          | put(char)  | put(char)         | put(char)         |
| secEscCar   | put(char)                          | put(char)  | put(char)         | put(char)         | -          | put(char)  | put(char)         | put(char)         |
| secEscStr   | put(char)                          | put(char)  | put(char)         | put(char)         | -          | put(char)  | put(char)         | put(char)         |
| comentUna   | Ø                                  | Ø          | Ø                 | Ø                 | Ø          | Ø          | Ø                 | Ø                 |
| comentMulti | Ø                                  | Ø          | Ø                 | Ø                 | -          | Ø          | Ø                 | Ø                 |
| posCierre   | Ø                                  | Ø          | Ø                 | Ø                 | -          | Ø          | Ø                 | Ø                 |
| fin         | -                                  | -          | -                 | -                 | -          | -          | -                 | -                 |

## Tabla 3: Entradas $\delta: Q \to \Sigma_O$

| Estado      | $\Sigma_O$ | 
|-------------|------------|
| inicio      | get(char)  |
| fuera       | get(char)  |
| posComent   | get(char)  |
| string      | get(char)  |
| caracter    | get(char)  |
| secEscCar   | get(char)  |
| secEscStr   | get(char)  |
| comentUna   | get(char)  |
| comentMulti | get(char)  |
| posCierre   | get(char)  |
| fin         | Ø          |

### Implementacion 1: Funciones
En esta primer implementacion desarrollada del automata, cada estado esta llevado a la práctica como una función independiente (como por ejemplo FUERA(), STRING(), CARACTER()). Cada función lee el caracter, luego con el uso de Switch Case, se decide el proximo estado y se llama a la siguiente función (puede llamarse recursivamente si el estado no cambia). Esta version podría decirse que es más estructurada pero posee el riesgo de desbordar la pila en archivos muy extensos.
*Estados*: Funciones. 
*Transiciones*: Selección estructurada.

### Implementacion 2: GOTO
La segunda implementacion desarollada fue la orientada al GOTO, una instrucción que se utiliza para transferir el control del programa a una ubicación específica. Estas ubicaciones son los mismos estados que son definidos como una etiqueta. En esta version se llama a la función main, lo cual evita la sobrecarga al llamar varias funciones, pero resulta menos estructurado.
*Estados*: Etiquetas. 
*Transiciones*: Selección estructurada.

### Make
En el make definimos 5 funciones, las cuales son  
`funciones`: se encarga de compilar la implementacion funcional en RemoveComments.  
`goto`:      se encarga de compilar la implementacion de goto   en RemoveComments.  
`automata`:  se ejecuta la funcion de dot que grafica el autómata creado en un archivo .svg.  
`benchmark`: esta funcion se explica en Test.  
`clean`:     elimina el ejecutable, archivos de resultado de benchmark y el grafico.  

### Test
El test de velocidad de ambos se puede realizar ejecutando `make benchmark` el cual mediante bash se encargara de compilar ambas funciones, guardar el tiempo actual (mediante `date +%s%3N`, que regista el tiempo en ms) ejecuta `./RemoveComments < test.c > resultado-{implementacion}.c` guarda en otra variable el tiempo e imprime la diferencia entre el tiempo mas nuevo y el mas viejo para saber cuanto tardó cada implementación.

### Conclusiones 
Realizamos las pruebas, y notamos que en promedio ambas implementaciones suelen tardar lo mismo, aunque hay veces donde una u otra pueden llegar a tardar mucho mas que la otra, pero en general, como dijimos, suelen tardar lo mismo.  
La implementacion funcional tiene un límite máximo de caracteres que puede imprimir, haciendo pruebas (duplicando el tamaño de `test.c`, llegando a las 1595 lineas) notamos que la funcion imprime únicamente 969 lineas de codigo, parando abrutamente en medio de un printf, sin indicar ningun tipo de error. Esta sitaucion con el tamaño predeterminado del `test.c` no ocurre, por lo que suponemos que se desencadena debido a llegar al límite del call stack, ya que la implementación con `goto` no tiene este problema.
