  # 💻 TP 2 : Fase de la Traduccion y Errores <img src="https://media.giphy.com/media/v1.Y2lkPTc5MGI3NjExZHFlemVwbm42ZmQxdmk0NjN5cXI5ZHhtcmV6ZW02czNrOGp2cm9peSZlcD12MV9zdGlja2Vyc19zZWFyY2gmY3Q9cw/QTfX9Ejfra3ZmNxh6B/giphy.gif" width="100" />


## Índice

## Indice

- [1- Preprocesador](#preprocesador)
- [2- Compilación](#compilacion)
- [3- Vinculación](#vinculacion)
- [4- Corrección de Bug](#correccion-de-bug)
- [5- Remoción de prototipo](#remocion-de-prototipo)
- [6- Compilación Separada: Contratos y Módulos](#compilacion)
- [Crédito Extra](#extra)


# Secuencia de Pasos

## 1- Preprocesador

- a) Se escribió hello2.c, que es una variante de hello.c.

- b) Se realiza el preprocesamiento de hello2.c (sin compilar),  generando hello2.i por medio del siguiente comando:
```
gcc -E hello2.c -o hello2.i
```

Conclusion: Se puede ver que en el archivo hello2.i se reemplaza lo que es la linea #include <stdio.h> por su contenido. Ademas se ve como reemplaza los comentarios con un espacio.
Analizando el archivo preprocesado se ve que hay varias líneas que hacen referencia a archivos header (.h) siendo estas las dependencias del stdio.h, incluido en hello2.c, el preprocesador buscará todas las dependencias necesarias del hello2.c indicándolas en hello2.i, siendo este el archivo que pasará a compilarse. Entre las dependencias podemos encontrar tanto el código de usuario como las líneas generadas por el preprocesador  para manejar dependencias y rastrear la precedencia del código.
En este punto se enfatiza en el manejo de dependencias antes de la compilacion, por lo que no surgen errores de compilación en esta fase.

- c) Se escribe el archivo hello3.c.

- d) Se declara el prototipo de print f: 
```
int printf(const char * restrict s, ...)
```

  - int : Se debe a que la documentación del estándar C y manuales indican que printf devuelve el número de caracteres impresos (excluyendo el carácter nulo de terminación) o un valor negativo si ocurre un error.
  - printf : Es una función estándar en C que se utiliza para imprimir una cadena de caracteres formateada a la salida estándar.
  - char * : Indica que "s" es un puntero a un carácter, lo que significa que debe apuntar a una cadena de caracteres.
  - const : indica que el puntero "s" no debe ser usado para modificar el contenido de la cadena a la que apunta.
  - restrict : Indica que el puntero  es el único medio por el cual se accederá al objeto que apunta durante la vida útil del puntero. Esto permite al compilador realizar optimizaciones en cuanto al llamado de la función. En este contexto, garantiza que la cadena a la que apuntas no se superpone con ningún otro argumento de printf.
  - (...) : Indica que printf es una función que acepta un número variable de argumentos, permitiendo así imprimir diferentes tipos y cantidades de datos.

- e) Se realiza el preprocesamiento del archivo hello3.c, generando asi el hello3.i:
```
gcc -E hello3.c -o hello3.i
```

- Diferencias entre hello3.c y hello3.i :
Las primeras lineas: 
- `# 0 "hello3.c"`
- `# 0 "<built-in>"`
- `# 0 "<command-line>"`
- `# 1 "hello3.c"`

Conclusion: podemos notar que a diferencia de lo ocurrido en hello2.i, el archivo hello3.i no presenta grancantidad de lineas, esto se debe a que en el archivo ".c" no se tiene; #include <stdio.h> (la biblioteca que contiene la definicion de la funcion printf), si no que se define unicamente la funcion que en principio se va a utilizar.

## 2_ Compilación

- a) Se procede a compilar el resultado y generar hello3.s por medio del siguiente comando:
```
gcc -S -o hello3.s hello3.c
```
Como era de esperarse, el compilador arroja errores de compilación:
  - La función main no termina con "}", nos indica un error de estructura incompleta en nuestro código.
  - Asimismo, se indica un posible error tipográfico, dado que la función prontf no fue declarada, sugiere que quizás quisimos utilizar otra función (printf).

- b) Se renombró hello3.c a hello4.c y se le agregó la llave que faltaba, por lo que hello4.c logró compilar.
  - Se corrigieron los errores del hello3.
  - Objetivo del codigo hello4.s: hace una llamada a prontf
Se procede a generar el archivo hello4.s compilando el hello4.c:
```
gcc -S -o hello4.s hello4.c
```

- c)

- d) Se compila y ensambla hello4.c, y el compilador arroja un archivo objeto, el cual contiene código máquina.
```
gcc -c -o hello4.o hello4.s
```

## 3_ Vinculación

- a) Se intentó vincular hello4.c con la biblioteca estándar por medio del siguiente comando:
```
gcc -o hello4 hello4.o
```
Como era de esperarse, no resuelve la referencia a 'prontf', informando el error: "undefined reference to `prontf'.

- b) Corregir lo necesario en hello4 para que vincule: Se corrigio el nombre de la funcion pront para que pueda vincular en un nuevo archivo hello5.c, este archivo se compilo y vinculo obteniendo así el ejecutable hello5.exe:
```
gcc -o hello5 hello5.c
```

- c) Al ejecutarse el hello5.exe hay un warning que indica que la variable i no se utiliza. Esto hace que no retorne lo esperado, incluso retorna valores distintos cada vez que el mismo es ejecutado. Para ejecutar el programa se utilizo el siguiente comando:
```
./hello5
```

## 4_ Corrección del Bug

- a) Correccion del Bug: Se corrigio el codigo incorporando la variable "i" en printf y al ejecutar funciono como se esperaba.

## 5_ Remoción de prototipo

- a) Se removió la declaración de 'printf' en hello6.c, y se renombró el archivo a hello7.c. El programa sigue funcionando como se esperaba.

- b) El archivo hello7.c funciona a pesar de no incluir la biblioteca stdio.h, esto se debe principalmente a que dentro del programa, gcc hace inferencias basándose en el nombre de la función "printf" y hace que nuestro código se vincule directamente con la biblioteca estándar, ya que asume que la función printf es la que se encuentra en dicha biblioteca.

  - 1. ¿Arroja error o warning? 
    *Arroja un warning.*
  - 2. ¿Qué es un prototipo y de qué maneras se puede generar?
    *Un prototipo es una declaracion anticipada de una funcion antes de su uso. Se puede generar declarando la funcion o mismo incluyendo un header que contenga el prototipo.*
  - 3. ¿Qué es una declaracion implicita de una funcion?
    *Ocurre cuando no declaramos la funcion y solo la invocamos*
  - 4. ¿Qué indica la especificación?
    *Indica que una funcion debe estar declarada antes de ser invocada.*
  - 5. ¿Como se comportan las principales implementaciones?
    *Puede ser que se comporten igual o quiza sean mas restrictivos algunos compiladores mas modernos.
  - 6. ¿Qué es una funcion built-in?
    *Es una funcion integrada es decir que se encuentra predefinida en la biblioteca estandar de C.*
  - 7. ¿Conjeture la razon por la cual gcc se comporta como se comporta?
    *El compilador gcc compila igualmente porque antes de c99 estaba permitido no declarar la funcion, entonces lo que hace gcc al permitir compilar igual es que permite que siga siendo compatible con los programas mas antiguos.*
      ¿Va realmente contra la especificacion?
    *No, porque la especificacion indica que pasaria si está todo bien pero si no, no indica que esté mal que compile.

## 6_Compilación Separada: Contratos y Módulos

- a) Se escribe studio1.c, la cual tiene la definición de prontf y dicha función es utilizada en hello8.c.

- b) Se generó el archivo hello8.exe pasando a gcc los dos archivos fuente por medio del siguiente comando:
`gcc studio1.c hello8.c -o hello8`
Luego se corrió el ejecutable y el mismo funcionó como se esperaba.

- c) ¿Qué ocurre si eliminamos o agregamos argumentos a la invocacion de prontf? 

*Si elimino argumentos: Compila igualmente*
*Si agrego parametros: No compila, aparece un error al generar el archivo .obj.*

Por otro lado, a la hora de generar el ejecutable, este no funciona como se espera, dado que en la etapa de vinculación, al combinar los archivos objetos para generar el ejecutable, las referencias a funciones no coincidirán.

- d) Se escribieron los archivos; studio.h (contrato), hello9.c (cliente que incluye el contrato) y studio2.c (proveedor que incluye el contrato). En este caso, agregar o quitar argumentos a la invocación de la función prontf devuelve errores de compilación dado que no se está cumpliendo con el prototipo o contrato declarado en hello9.c por medio del include.
 
¿Qué ventaja da incluir el contrato en los clientes y en el proovedor?
*Una ventaja puede ser implementar la funcion sin tener que preocuparse por lo que tenga dentro, ademas de la reutilizacion. Otra ventaja es que permite que el codigo sea mas mantenible y modular. Todo esto resulta en un código más robusto pero menos propenso a errores.*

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
