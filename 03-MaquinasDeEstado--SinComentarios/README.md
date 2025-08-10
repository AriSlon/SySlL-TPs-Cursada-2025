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

Q = {Inicio, Fuera, String, Secuencia escape string, Posible comentario, Comentario multilínea, Posible cierre de comentario multilínea, Comentario una línea, Fin+, Caracter, Secuencia escape carácter}

$\Sigma$ = ASCII

$Q_0 \in Q$ = {Inicio}

$F \in Q$ = {Fin+}

$T: Q \times \Sigma \to Q$ es la función de transiciones definida en la siguiente tabla:


### Implementacion 1: Funciones
Esta primer implementacion del automata tiene una vision funcional, en la que cada estado esta representado en una funcion.

### Implementacion 2: GOTO
La segunda implementacion desarollada fue la otientada al GOTO, una instrucción que se utiliza para transferir el control del programa a una ubicación específica, identificada por una etiqueta, dentro del mismo bloque de código. 

### Make

### Test

### Conclusiones 

