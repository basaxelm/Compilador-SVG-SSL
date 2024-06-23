  # 💻 TP 2 : Fase de la Traduccion y Errores <img src="https://media.giphy.com/media/v1.Y2lkPTc5MGI3NjExZHFlemVwbm42ZmQxdmk0NjN5cXI5ZHhtcmV6ZW02czNrOGp2cm9peSZlcD12MV9zdGlja2Vyc19zZWFyY2gmY3Q9cw/QTfX9Ejfra3ZmNxh6B/giphy.gif" width="100" />

# 👥 Integrantes del Grupo
- **limberthEstrada** (176.499-8) Estrada, Limberth Daniel
- **matibapti** (156.359-2) Baptista, Matias
- **UsuarioGitHub** (Legajo) Carreras, Gabriel Martin
- **UsuarioGitHub** (Legajo) Gerez, Florencia Ayelen
- **UsuarioGitHub** (Legajo) Herbas Montero, Axel Junior
- nmmeli (203.826-2) Martino, Nehuen Oscar
- **UsuarioGitHub** (Legajo) Miranda, Maria Belen
- **UsuarioGitHub** (208.125-8) Ramirez Alarcon, Nataly Nicole
- IvanSamokec (167.434-1) Samokec, Ivan


# Indice

- [💻 TP 2 : Fase de la Traduccion y Errores ](#-tp-2--fase-de-la-traduccion-y-errores-)
- [👥 Integrantes del Grupo](#-integrantes-del-grupo)
- [Indice](#indice)
- [Funciones de nuestro compilador para limitar el inicio y fin de las fases de traducción:](#funciones-de-nuestro-compilador-para-limitar-el-inicio-y-fin-de-las-fases-de-traducción)
    - [\[Preprocesamiento\]](#preprocesamiento)
    - [\[Compilación\]](#compilación)
    - [\[Ensamblado\]](#ensamblado)
- [Secuencia de Pasos](#secuencia-de-pasos)
  - [1- Preprocesador](#1--preprocesador)
  - [2\_ Compilación](#2_-compilación)
  - [3\_ Vinculación](#3_-vinculación)
  - [4\_ Corrección del Bug](#4_-corrección-del-bug)
  - [5\_ Remoción de prototipo](#5_-remoción-de-prototipo)
  - [6\_Compilación Separada: Contratos y Módulos](#6_compilación-separada-contratos-y-módulos)
  - [Crédito Extra](#crédito-extra)
    - [Ventajas:](#ventajas)
    - [Desventajas:](#desventajas)


# Funciones de nuestro compilador para limitar el inicio y fin de las fases de traducción:

### [Preprocesamiento]
- **-E:** Ejecuta solo la fase de preprocesamiento y muestra el resultado en la salida estándar.

### [Compilación]
- **-S:** Ejecuta el preprocesamiento y la compilación, generando el código ensamblador.

### [Ensamblado]
- **-c:** Ejecuta el preprocesamiento, compilación y el ensamblado, generando el código objeto.

> Referencia: https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html


# Secuencia de Pasos

## 1- Preprocesador

a) Se escribió hello2.c, que es una variante de hello.c.

b) Se realiza el preprocesamiento de hello2.c (sin compilar),  generando hello2.i por medio del siguiente comando:
```
gcc -E hello2.c -o hello2.i
```

Conclusion: Se puede ver que en el archivo hello2.i se reemplaza lo que es la linea #include <stdio.h> por su contenido. Ademas se ve como reemplaza los comentarios con un espacio.
Analizando el archivo preprocesado se ve que hay varias líneas que hacen referencia a archivos header (.h) siendo estas las dependencias del stdio.h, incluido en hello2.c, el preprocesador buscará todas las dependencias necesarias del hello2.c indicándolas en hello2.i, siendo este el archivo que pasará a compilarse. Entre las dependencias podemos encontrar tanto el código de usuario como las líneas generadas por el preprocesador  para manejar dependencias y rastrear la precedencia del código.
En este punto se enfatiza en el manejo de dependencias antes de la compilacion, por lo que no surgen errores de compilación en esta fase.

c) Se escribe el archivo hello3.c.

d) Se declara el prototipo de print f: 
```
int printf(const char * restrict s, ...)
```

  - int : Se debe a que la documentación del estándar C y manuales indican que printf devuelve el número de caracteres impresos (excluyendo el carácter nulo de terminación) o un valor negativo si ocurre un error.
  - printf : Es una función estándar en C que se utiliza para imprimir una cadena de caracteres formateada a la salida estándar.
  - char * : Indica que "s" es un puntero a un carácter, lo que significa que debe apuntar a una cadena de caracteres.
  - const : indica que el puntero "s" no debe ser usado para modificar el contenido de la cadena a la que apunta.
  - restrict : Indica que el puntero  es el único medio por el cual se accederá al objeto que apunta durante la vida útil del puntero. Esto permite al compilador realizar optimizaciones en cuanto al llamado de la función. En este contexto, garantiza que la cadena a la que apuntas no se superpone con ningún otro argumento de printf.
  - (...) : Indica que printf es una función que acepta un número variable de argumentos, permitiendo así imprimir diferentes tipos y cantidades de datos.

> Referencias:
> - El lenguaje de programación de Kernighan & Ritchie, Capitulo 7: Entrada y Salida (Sección 7.2 - Salida con formato - printf), Capitulo 5: Apuntadores y arreglos (Sección 5.5 - Apuntadores a caracteres, y funciones), 
> - N1570 - ISO/IEC 9899:201x - C11 (Sección 6.7.3.1  Formal deﬁnition of restrict)


e) Se realiza el preprocesamiento del archivo hello3.c, generando asi el hello3.i:
```
gcc -E hello3.c -o hello3.i
```

- Diferencias entre hello3.c y hello3.i :
Las primeras lineas: 
- `# 0 "hello3.c"`
- `# 0 "<built-in>"`
- `# 0 "<command-line>"`
- `# 1 "hello3.c"`

Conclusion: Podemos notar que a diferencia de lo ocurrido en hello2.i, el archivo hello3.i no presenta gran cantidad de lineas, esto se debe a que en el archivo ".c" no tiene la directiva `#include <stdio.h>` (la biblioteca que contiene la definicion de la funcion printf), si no que se define unicamente la funcion que en principio se va a utilizar.

## 2_ Compilación

a) Se procede a compilar el resultado y generar hello3.s por medio del siguiente comando:
```
gcc -S -o hello3.s hello3.c
```
Como era de esperarse, el compilador arroja errores de compilación:
  - La función main no termina con "}", nos indica un error de estructura incompleta en nuestro código.
  - Asimismo, se indica un posible error tipográfico, dado que la función prontf no fue declarada, sugiere que quizás quisimos utilizar otra función (printf).

b) Se renombró hello3.c a hello4.c y se le agregó la llave que faltaba, por lo que hello4.c logró compilar.
  - Se corrigieron los errores del hello3.
  - Objetivo del codigo hello4.s: hace una llamada a prontf.

Se procede a generar el archivo hello4.s compilando sin ensamblar el hello4.c:
```
gcc -S -o hello4.s hello4.c
```

c) Es un lenguaje de programación de bajo nivel que se utiliza para programar microprocesadores. Es una representación simbolica del código de máquina, lo que significa que es la forma más legible para un programador de entender las instrucciones especificas de cada arquitectura de procesador. Fue usado principalmente en los inicios del desarrollo de software, cuando aún no se contaba con potentes lenguajes de alto nivel y los recursos eran limitados. Actualmente se utiliza con frecuencia en ambientes académicos y de investigación, especialmente cuando se requiere la manipulación directa de hardware, alto rendimiento, o un uso de recursos controlado y reducido. También es utilizado en el desarrollo de controladores de dispositivo (en inglés, device drivers) y en el desarrollo de sistemas operativos, debido a la necesidad del acceso directo a las instrucciones de la máquina.

El objetivo del código es imprimir en la salida estándar la cadena "La respuesta es 42" utilizando la función `printf`. El valor 42 se asigna a una variable "i" y luego se formatea junto con la cadena "La respuesta es %d \n"

> Referencia: https://es.wikipedia.org/wiki/Lenguaje_ensamblador

d) Se compila y ensambla hello4.c, y el compilador arroja un archivo objeto, el cual contiene código máquina.
```
gcc -c -o hello4.o hello4.s
```

## 3_ Vinculación

a) Se intentó vincular hello4.c con la biblioteca estándar por medio del siguiente comando:
```
gcc -o hello4 hello4.o
```
Como era de esperarse, no resuelve la referencia a 'prontf', informando el error: "undefined reference to `prontf'.

b) Corregir lo necesario en hello4 para que vincule: Se corrigio el nombre de la funcion pront para que pueda vincular en un nuevo archivo hello5.c, este archivo se compilo y vinculo obteniendo así el ejecutable hello5.exe:
```
gcc -o hello5 hello5.c
```

c) Al ejecutarse el hello5.exe hay un warning que indica que la variable i no se utiliza. Esto hace que no retorne lo esperado, incluso retorna valores distintos cada vez que el mismo es ejecutado. Para ejecutar el programa se utilizo el siguiente comando:
```
./hello5
```

## 4_ Corrección del Bug

a) Correccion del Bug: Se corrigio el codigo incorporando la variable "i" en printf y al ejecutar funciono como se esperaba.

## 5_ Remoción de prototipo

a) Se removió la declaración de 'printf' en hello6.c, y se renombró el archivo a hello7.c. El programa sigue funcionando como se esperaba.

b) El archivo hello7.c funciona a pesar de no incluir la biblioteca stdio.h, esto se debe principalmente a que dentro del programa, gcc hace inferencias basándose en el nombre de la función "printf" y hace que nuestro código se vincule directamente con la biblioteca estándar, ya que asume que la función printf es la que se encuentra en dicha biblioteca.

   1. **¿Arroja error o warning?** Arroja un warning.
   2. **¿Qué es un prototipo y de qué maneras se puede generar?** Un prototipo es una declaracion anticipada de una funcion antes de su uso. Se puede generar declarando la funcion o mismo incluyendo un header que contenga el prototipo.
  > Referencia: El lenguaje de programación de Kernighan & Ritchie, Capitulo 1 (Sección 1.7 Funciones)

   3. **¿Qué es una declaracion implicita de una funcion?** Ocurre cuando no declaramos la funcion y solo la invocamos

  > Referencia: https://www.ibm.com/docs/es/i/7.5?topic=definitions-function-declarations

   4. **¿Qué indica la especificación?** Indica que una funcion debe estar declarada antes de ser invocada.

  > Referencia: N1570 - ISO/IEC 9899:201x - C11 (Sección 6.5.2.2 Function calls, P6)

   5. **¿Como se comportan las principales implementaciones?** Las primeras implementaciones de C permitían llamadas a funciones sin prototipo, generando un prototipo implícito; actualmente para mantener compatibilidad con versiones anteriores se emite una advertencia para alertar a un programador de un posible error.

  > Referencia: ISO/IEC 9899:1989 (Sección 3.3.2.2)

   6. **¿Qué es una funcion built-in?** Se trata de una función que está integrada directamente en el compilador. El compilador conoce su prototipo sin necesidad de incluir un encabezado. Además, incluye versiones integradas (built-in) de muchas funciones de la biblioteca estándar de C, incluyendo printf.

  > Referencia: https://gcc.gnu.org/onlinedocs/gcc/Other-Builtins.html

   7. **¿Conjeture la razon por la cual gcc se comporta como se comporta?** El compilador gcc compila igualmente porque antes de c99 estaba permitido no declarar la funcion, entonces lo que hace gcc al permitir compilar igual es que permite que siga siendo compatible con los programas mas antiguos.
      **¿Va realmente contra la especificacion?** No, porque la especificacion indica que pasaria si está todo bien pero si no, no indica que esté mal que compile.

## 6_Compilación Separada: Contratos y Módulos

a) Se escribe studio1.c, la cual tiene la definición de prontf y dicha función es utilizada en hello8.c.

b) Se generó el archivo hello8.exe pasando a gcc los dos archivos fuente por medio del siguiente comando:
```
gcc studio1.c hello8.c -o hello8
```
Luego se corrió el ejecutable y el mismo funcionó como se esperaba.

> Referencia: https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html#Overall-Options

c) ¿Qué ocurre si eliminamos o agregamos argumentos a la invocacion de prontf? 

Ya sea eliminando o agregando argumentos, se produciría errores de compilación. Esto se debe a qué no hay un contrato establecido entre las unidades de traducción `hello8.c` y `stdio1.c` sobre la interfaz de la función `prontf`. El compilador de C asumirá que `prontf` toma cualquier número de argumentos de cualquier tipo (porque no tiene información sobre su interfaz real) y permitirá que el código compile, y eso producirá un error porque la definición real de `prontf` no coincide con la asumida. Ya sea que agreguemos o eliminemos, siempre fallará en el paso de enlace porque la llamada no coincide con la definición.

d) Se escribieron los archivos; studio.h (contrato), hello9.c (cliente que incluye el contrato) y studio2.c (proveedor que incluye el contrato). En este caso, agregar o quitar argumentos a la invocación de la función prontf devuelve errores de compilación dado que no se está cumpliendo con el prototipo o contrato declarado en hello9.c por medio del include.
 
¿Qué ventaja da incluir el contrato en los clientes y en el proovedor?
*- Verificación de tipos en tiempo de compilación: Se puede verificar que los tipos de los argumentos pasados a 'prontf' coincidan con los tipos declarados en su prototipo. Esto ayuda a detectar errores en tiempo de compilación.
- Documentación de interfaz: Facilita la comprensión y el uso correcto de la función por parte de los clientes, al tener acceso a la declaración de la función y los tipos de datos esperados.
- Facilita el mantenimiento: Al tener un contrato separado, es decir, tener la interfaz por un lado y la implementación por otro lado, se logra una separación clara, esto puede permitir al proveedor modificar la implementación de `prontf` sin afectar a los clientes, siempre y cuando se mantenga el contrato.
- Reutilización y modularidad: Al tenerlo separa    do en un archivo encabezado, puede ser incluido y utilizado en multiples archivos fuente.
- Prevención de declaraciones implícitas: Para evitar comportamientos inesperados.
- Ocultamiento de información: Al tenerlo todo en un archivo encabezado, el cliente solo necesita saber cómo llamar a las funciones, no como funcionan internamente.*

## Crédito Extra

- ¿Qué son las bibliotecas?
*Son un conjunto de codigo predefinido que propociona funciones o variables para realizar tareas especificas*
- ¿Se pueden distribuir?
*Las bibliotecas pueden ser distribuidas junto con el código fuente de un programa o como archivos compilados listos para su uso.*
- ¿Son portables?
*Las bibliotecas pueden ser portables si están escritas en un lenguaje de programación portable y compiladas para múltiples plataformas.*
- ¿Cuales son sus ventajas y desventajas?

### Ventajas:
*Reutilización de código: Las bibliotecas permiten reutilizar código ya escrito en múltiples programas, lo que ahorra tiempo y esfuerzo en el desarrollo de software.
Modularidad: Las bibliotecas promueven el diseño modular al dividir el código en unidades lógicas, lo que facilita el mantenimiento y la depuración del código.
Eficiencia: Al utilizar bibliotecas precompiladas, se puede mejorar la eficiencia y el rendimiento de los programas al evitar la redundancia de código.*

### Desventajas:
*Dependencia: Los programas que utilizan bibliotecas dependen de esas bibliotecas. Si una biblioteca cambia o desaparece, los programas que la utilizan pueden dejar de funcionar correctamente.
Tamaño: Las bibliotecas pueden aumentar el tamaño de los ejecutables, especialmente si se incluyen muchas funciones que no se utilizan.
Conflictos de versión: Los conflictos de versión pueden ocurrir si diferentes programas dependen de diferentes versiones de una biblioteca.* 

> Referencia: https://es.wikipedia.org/wiki/Biblioteca_(informática)
