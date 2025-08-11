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
-  Ninguna de las implementaciones debe ser la Implementación #1: estado como variable y transiciones con selección estructurada.
- Indicar para la implementación cómo se representan los estados y cómo las transiciones.
- Respetar la máquina de estado especificada, en cada implementación utilizar los mismos nombres de estado y cantidad de transiciones.
- En el caso que sea necesario, utilizar enum, y no define.
- Diseñar el archivo Makefile para que construya una, otra o ambas implementaciones, y para que ejecute las pruebas.

## Resolución
### Trabajo en sí
Diseñamos la maquina de estados de forma teorica, hicimos el digrafo de los estados con sus respectivas transiciones y especificamos la maquina.
Definimos el automata mediante la 5-upla:

Q = {inicio, fuera, string, caracter, secEscCar, secEscStr, posComent, comentMulti, comentUna, posCierre, fin}

$\Sigma_I$ = {/, ", ′, ∗, \, EOF, n, otros} (Siendo otros = ASCII-{/, ", ′, ∗, \, EOF, \n})

$\Sigma_O$ = {put(char), put(/), put(n), ∅}

$Q_0 \in Q$ = {inicio}

$F \in Q$ = {fin}

$\Sigma: Q \times \Sigma \to Q$ es la función de transiciones definida en la tabla 1:

$\lambda: Q \times \Sigma \to \Gamma$ es la función de salida definida en la tabla 2:

## Tabla 1: Transiciónes $\Sigma: Q \times \Sigma \to Q$ (estado siguiente)

| Estado      | ASCII - { /, ", ', EOF, *, \n, \ } | /           | "           | '           | EOF         | *           | \n          | \           |
|-------------|------------------------------------|-------------|-------------|-------------|-------------|-------------|------------ |-------------|
| inicio      | fuera                              | posComent   | string      | caracter    | fin         | fuera       | fuera       | -           |
| fuera       | fuera                              | posComent   | string      | caracter    | fin         | fuera       | fuera       | -           |
| posComent   | fuera                              | comentUna   | fuera       | fuera       | fuera       | comentMulti | fuera       | -           |
| string      | string                             | string      | fuera       | string      | string      | string      | string      | secEscStr   |
| caracter    | caracter                           | caracter    | caracter    | fuera       | caracter    | caracter    | caracter    | secEscCar   |
| secEscCar   | caracter                           | caracter    | caracter    | caracter    | caracter    | caracter    | caracter    | caracter    |
| secEscStr   | string                             | string      | string      | string      | string      | string      | string      | string      |
| comentUna   | comentUna                          | comentUna   | comentUna   | comentUna   | fin         | comentUna   | fuera       | comentUna   |
| comentMulti | comentMulti                        | comentMulti | comentMulti | comentMulti | comentMulti | posCierre   | comentMulti | comentMulti |
| posCierre   | comentMulti                        | fuera       | comentMulti | comentMulti | comentMulti | comentMulti | comentMulti | comentMulti |
| fin         | -                                  | -           | -           | -           | -           | -           | -           | -           |

## Tabla 2: Salidas $\lambda: Q \times \Sigma \to \Gamma$ 

(HAY QUE REVISARLA)
| Estado      | ASCII - { /, ", ', EOF } | /          | "          | '          | EOF        | *          | \n         |
|-------------|---------------------------|------------|------------|------------|------------|------------|------------|
| inicio      | put(char)                 | Ø          | put(char)  | put(char)  | Ø          | -          | -          |
| fuera       | put(char)                 | put(\n)    | put(char)  | put(char)  | Ø          | -          | -          |
| posComent   | put(/), put(char)         | Ø          | -          | -          | -          | Ø          | -          |
| string      | put(char)                 | -          | put(char)  | -          | -          | -          | put(char)  |
| caracter    | put(char)                 | -          | -          | put(char)  | -          | -          | put(char)  |
| secEscCar   | put(char)                 | -          | -          | -          | -          | -          | -          |
| secEscStr   | put(char)                 | -          | -          | -          | -          | -          | -          |
| comentUna   | Ø                         | -          | -          | -          | Ø          | -          | -          |
| comentMulti | Ø                         | -          | -          | -          | -          | Ø          | -          |
| posCierre   | Ø                         | Ø          | -          | -          | -          | -          | -          |
| fin         | -                         | -          | -          | -          | -          | -          | -          |


### Implementacion 1: Funciones
Esta primer implementacion del automata cada estado esta implementado como una función independiente (como por ejemplo FUERA(), STRING(), CARACTER()). Cada función lee el caracter, luego con el uso de Switch Case, se decide el proximo estado y se llama a la siguiente función (puede llamarse recursivamente si el estado no cambia). Esta version podría decirse que es más estructurada pero posee el riesgo de desbordar la pila en archivos muy extensos.

### Implementacion 2: GOTO
La segunda implementacion desarollada fue la otientada al GOTO, una instrucción que se utiliza para transferir el control del programa a una ubicación específica. Estas ubicaciones son los mismos estados que son definidos como una etiqueta. En esta version se llama a la función main, lo cual evita la sobrecarga al llamar varias funciones, pero resulta menos estructurado.

### Make

### Test

### Conclusiones 

