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

# TP 01 Fases de la Traducción y Errores

## Enunciado
### Objetivo
  - identificar las fases del proceso de traducción o Build y los posibles errores asociados a cada fase. 
  - ejecutar las fases de traducción una a una, detectando y corrigendo errores, registrando las conclusiones en este archivo. 

### Temas
  - Fases de traducción. 
  - Preprocesamiento.
  - Compilación.
  - Ensamblado.
  - Vinculación (Link).
  - Errores en cada fase.
  - Compilación separada.

### Problema
  En este trabajo vamos a ir paso por paso en el proceso de compilación de un programa, reforzando nuestros conocimiento tanto de compilación como de contratos
### Tareas
- Investigar las funcionalidades y opciones que el compilador, presenta para limitar el inicio y fin de las fases de traducción.
- Poner en práctica lo que se investigó. Transcribiendo al readme.md cada comando ejecutado y su resultado o error correspondiente, las conclusiones y la resolución de los puntos solicitados con la misma numeración de la secuencia de pasos.

### Restricciones
- El programa ejemplo debe enviar por stdout la frase La respuesta es 42, el valor 42 debe surgir de una variable.

## Resolución

### Investigación
Primero investigamos las funcionalidades y opciones que trae nuestro compilador `gcc` y descubrimos que estas configuraciones son "case sensitive":

```bash
gcc -E main.c -o main.i # -E preprocesa el archivo (de .c a .i)
gcc -S main.i -o main.s # -S compila el programa (de .i a .s)
gcc -c main.s -o main.o # -c ensambla el programa (de .s a .o)
gcc main.o -o program 	# vincula los objetos (de .o a .exe)
#si se quiere vincular mas de uno se agregan sucesivamente, ej: "gcc p1.o p2.o -o program"
``` 

### Secuencia de pasos
#### 1. Preprocesador
**a.** Escribir [hello2.c](./hello2.c), que es una variante de hello.c:
```c
#include <stdio.h>
int/*medio*/main(void){
 int i=42;
 prontf("La respuesta es %d\n")
``` 
\
**b.** Preprocesar [hello2.c](./hello2.c), no compilar, y generar hello2.i. 

Al principio del archivo aparecieron varias declaraciones de funciones que pertenecen a stdio.h, además desapareció el #include pero aparecieron nuevos `#`
> Al investigar descubrimos que suelen ser un número seguido de una librería o ruta de archivo junto con otros numeros "flags" que brindan información del contexto de los archivos y líneas, siendo utilizadas principalmente por el compilador y depuradores para rastrear de dónde provienen las líneas de código (y errores).

Por lo que lo único que hizo fue incluir declaraciones de la biblioteca estándar, cambiar los comentarios por un espacio, borrar el `#include`. Al final del archivo `hello2.i` se encuentra el código de [hello2.c](./hello2.c). 
\
**c.** Escribir [hello3.c](./hello3.c), una nueva variante::
```c
int printf(const char * restrict s, ...);

int main(void){ 
int i=42; 
prontf("La respuesta es %d\n");
``` 
 \
**d.** Investigar e indicar la semántica de la primera línea.
```c 
int printf(const char * restrict s, ...);
```
 Es una declaración de una función que acepta `n` parámetros (denotado por el , `...`), el primero siendo una lista de caracteres la cual no va a ser capaz de modificarla (denotado por el `const`) y ningún otro puntero va a acceder a ese dato (denotado por el `restrict`). 

 ***e.*** Preprocesar [hello3.c](./hello3.c), no compilar, y generar hello3.i. Buscar
diferencias entre [hello3.c](./hello3.c) y hello3.i. 
difieren simplemente en 4 líneas que fueron agregadas al principio del `hello3.i`, las cuales son: 

``` c
# 0 "hello3.c" 
# 0 "<built-in>" 
# 0 "<command-line>" 
# 1 "hello3.c"
```
las cuales ya fueron explicadas en el punto b
\

#### 2. Compilación
***a.*** Compilar el resultado y generar `hello3.s`, no ensamblar. 
Al querer compilar nos mostró un error
```
hello3.c: In function 'main':
hello3.c:4:1: warning: implicit declaration of function 'prontf'; did you mean 'printf'?
[-Wimplicit-function-declaration]
4 | prontf("La respuesta es %d\n");
  | ^~~~~~
  | printf
hello3.c:4:1: error: expected declaration or statement at end of input
```
\
***b.*** Corregir solo los errores, no los warnings, en el nuevo archivo [hello4.c](./hello4.c) y empezar de nuevo, generar hello4.s, no ensamblar. 

Corregimos el error que se encontraba en la definición de `main` (la cual le faltaba el cierre de llave)

***c.*** Leer hello4.s, investigar sobre lenguaje ensamblador, e indicar de forma sintética cual es el objetivo de ese código. 

el archivo hello4.s contiene un código ensamblador generado por el gcc, guarda en memoria unas variables como “la respuesta es %d\12\0” para después realizar unas operaciones con registros para configurar el entorno de ejecución para luego llamar a una función “prontf”

***d.*** Ensamblar hello4.s en hello4.o, no vincular.

Al ensamblar hello4.s en hello4.o, crea hello4.o, archivo que no es legible por el editor de texto.

#### 3. Vinculación
***a.*** Vincular hello4.o con la biblioteca estándar y generar el ejecutable.
 
 Al intentar vincular hello4.o con la biblioteca estandar de c ocurrió un error
```
C:/msys64/ucrt64/bin/../lib/gcc/x86_64-w64-mingw32/13.2.0/../../../../x86_64-w64-mingw32/
bin/ld.exe: hello4.0:hello4.c:(.text+0x1f): undefined reference to `prontf'
collect2.exe: error: Id returned 1 exit status
```

 
***b.*** Corregir en hello5.c y generar el ejecutable. Solo corregir lo necesario para que vincule. 

la correxion que realizamos fue la modificación de la llamada a `prontf`, ahora llamamos a `printf`.

***c.*** Ejecutar y analizar el resultado.

Como en el código no específica la `i` que creamos para el `%d` del `printf`, se empiezan a mostrar en pantalla números aleatorios:
``` 
PS C:\Users\tomas\Desktop\TP1 SSL> .hello5.exe
La respuesta es -717559296
PS C:\Users\tomas\Desktop\TP1 SSL> .hello5.exe
La respuesta es 534440512
PS C:\Users\tomas\Desktop\TP1 SSL> .hello5.exe
La respuesta es 1381886816
PS C:\Users\tomas\Desktop\TP1 SSL> .hello5.exe
La respuesta es -1417221952
```
#### 4. Corrección de Bug
***a.*** Corregir en [hello6.c](./hello6.c) y empezar de nuevo; verificar que funciona como se espera.

corregimos el bug (la falta del segundo parámetro en `printf`) y ahora todo funciona como es debido, se imprime `La respuesta es 42`

#### 5. Remoción de prototipo
***a.*** Escribir [hello7.c](./hello7.c), una nueva variante:
``` c
int main(void){
	int i=42;
	printf("La respuesta es %d\n", i);
}
```
\
***b.*** Explicar porqué funciona; para eso, considerar las siguientes preguntas:
***i.*** ¿Arroja error o warning? 

Arroja 2 warnings
```
hello7.c: In function 'main':
hello7.c:3:5: warning: implicit declaration of function 'printf' [-Wimplicit-function-declaration] 
    3 |    printf("La respuesta es %d\n", i);
	  |    ^~~~~~
hello7.c:1:1: note: include <stdio.h>' or provide a declaration of 'printf'
  +++ |+#include <stdio.h>
	1 | int main(void) {
hello7.c:3:5: warning: incompatible implicit declaration of built-in function 'printf' [-Wbuiltin-declaration-mismatch]     							
	3 |    printf("La respuesta es %d\n", i);
	  |    ^~~~~~
hello7.c:3:5: note: include <stdio.h>' or provide a declaration of 'printf'
```
\
***ii.*** ¿Qué es un prototipo y de qué maneras se puede generar? 

EL prototipo de una función es su nombre, el tipo de dato de retorno y parámetros que recibe, sin tener en cuenta su desarrollo y se genera declarando la función antes de su definición

***iii.*** ¿Qué es una declaración implícita de una función? 

Una declaración implícita de función ocurre cuando se llama a una función sin haberla declarado previamente. Esto empezó en el estándar `C89` pero a partir del estándar `C99` es algo que ya no es aceptado

***iv.*** ¿Qué indica la especificación?

La especificación (las cuales son por ejemplo, `C99`, `C11`, `C17`) son las definiciones de qué elementos sintácticos y semánticos son válidos en un programa en `c` y cómo debe comportarse el compilador frente a errores

***v.*** ¿Cómo se comportan las principales implementaciones? 

Las principales implementaciones, se comportan siguiendo los estándares del lenguaje en el que se está trabajando. Por ejemplo en `gcc`, se lanza un error si se utiliza una función sin declarar. esto pasa en casi todos los compiladores modernos, donde en general, se rechazan las declaraciones implícitas de las funciones

***vi.*** ¿Qué es una función built-in? 

Una función `built-in` es una función integrada en el compilador la cual no requiere ser definida por el programador y tampoco se encuentra en las bibliotecas estándar. Son más eficientes, pueden ser reemplazadas por instrucciones de bajo nivel de assembler y suelen utilizarse para ofrecer operaciones específicas del compilador.

***vii.*** ¿Conjeture la razón por la cual gcc se comporta como se comporta? ¿Va realmente contra la especificación?

Como `gcc` sigue el estándar `C17` (posterior a `C99`) no permite el utilizar una declaración implícita de una función, porque como se mencionó previamente es algo que va en contra de la especificación del estándar, el cual los compiladores deben seguir al pie de la letra

#### 6. Compilación Separada: Contratos y Módulos
***a.*** Escribir [studio1.c](./studio1.c) (sí, studio1, no stdio) y [hello8.c](./hello8.c). 
***b.*** Investigar como en su entorno de desarrollo puede generar un programa ejecutable que se base en las dos unidades de traducción (i.e., archivos fuente, archivos con extensión .c). Luego generar ese ejecutable y probarlo

Para realizar un archivo ejecutable con 2 o más códigos en `c` en `gcc` se realiza poniendo uno después de otro todos los archivos, es decir algo como: `gcc file1.c file2.c -o ejecutable`

***c.*** Responder ¿qué ocurre si eliminamos o agregamos argumentos a la invocación de prontf? Justifique.

Compila pero tira warnings que, según lo investigado, si no hay un prototipo de la función lleva a resultado indefinido.

***d.*** Revisitar el punto anterior, esta vez utilizando un contrato de interfaz en un archivo header.

***i.*** Escribir el contrato en [studio.h](./studio.h).

***ii.*** Escribir [hello9.c](./hello9.c), un cliente que sí incluye el contrato.

***iii.*** Escribir [studio2.c](./studio2.c), el proveedor que sí incluye el contrato.

La ventaja que da es que fuerza al proveedor y al cliente a utilizar y definir la función como se establece en el contrato, reforzando la seguridad en el programa ya que todas las partes tienen que cumplir lo previamente establecido en el archivo h
