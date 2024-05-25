  # 💻 TP 2 : Fase de la Traduccion y Errores <img src="https://media.giphy.com/media/v1.Y2lkPTc5MGI3NjExZHFlemVwbm42ZmQxdmk0NjN5cXI5ZHhtcmV6ZW02czNrOGp2cm9peSZlcD12MV9zdGlja2Vyc19zZWFyY2gmY3Q9cw/QTfX9Ejfra3ZmNxh6B/giphy.gif" width="100" />


## Índice

- [Hello2](#hello2)
- [Hello3](#hello3)
- [Hello4](#hello4)
- [Hello5](#hello5)
- [Hello6](#hello6)
- [Hello7](#hello7)
- [Hello8](#hello8)
- [Hello9](#hello9)


## Hello2
Conclusion: Se puede ver que en el archivo hello2.i se reemplaza lo que es la linea #include <stdio.h> por su contenido.
Ademas se ve como reemplaza los comentarios con un espacio.

## Hello3
- Semantica de int printf(const char * restrict s, ...) : 
Declaracion de printf

- Diferencias entre hello3.c y hello3.i :
Las primeras lineas: 
- `# 0 "hello3.c"`
- `# 0 "<built-in>"`
- `# 0 "<command-line>"`
- `# 1 "hello3.c"`

## Hello4
- Se corrigen los errores del hello3.
- Objetivo del codigo hello4.s: hace una llamada a prontf
## Hello5
- Corregir lo necesario en hello4 para que vincule: Se conrrigio el nombre de la funcion pront para que pueda vincular. 
Al ejecutarse hay un warning que indica que la variable i no se utiliza.
## Hello6
-Correccion del Bug: Se corrigio y funciona como se espera.

## Hello7
1. ¿Arroja error o warning? 
*Arroja un warning.*

2. ¿Qué es un prototipo y de qué maneras se puede generar?
*Un prototipo es una declaracion anticipada de una funcion antes de su uso. Se puede generar declarando la funcion o mismo incluyendo un header que contenga el prototipo.*
3. ¿Qué es una declaracion implicita de una funcion?
*Ocurre cuando no declaramos la funcion y solo la invocamos*
4. ¿Qué indica la especificación?
*Indica que una funcion debe estar declarada antes de ser invocada.*
5. ¿Como se comportan las principales implementaciones?
Puede ser que se comporten igual o quiza sean mas restrictivos algunos compiladores mas modernos.
6. ¿Qué es una funcion built-in?
*Es una funcion integrada es decir que se encuentra predefinida en la biblioteca estandar de C.*
7. ¿Conjeture la razon por la cual gcc se comporta como se comporta?
*El compilador gcc compila igualmente porque antes de c99 estaba permitido no declarar la funcion, entonces lo que hace gcc al permitir compilar igual es que permite que siga siendo compatible con los programas mas antiguos.*
¿Va realmente contra la especificacion?
No, porque la especificacion indica que pasaria si está todo bien pero si no, no indica que esté mal que compile.

## Hello8
- ¿Qué ocurre si eliminamos o agregamos argumentos a la invocacion de prontf? 
*Si elimino argumentos: Compila igualmente*
*Si agrego parametros: No compila, aparece un error al generar el archivo .obj.
## Hello9
- ¿Qué ventaja da incluir el contrato en los clientes y en el proovedor?
*Una ventaja puede ser implementar la funcion sin tener que preocuparse por lo que tenga dentro, ademas de la reutilizacion. Otra ventaja es que permite que el codigo sea mas mantenible y modular.s*
## Credito extra
- ¿Qué son las bibliotecas?
- ¿Se oueden distribuir?
- ¿Son portables?
- ¿Cuales son sus ventajas y desventajas?