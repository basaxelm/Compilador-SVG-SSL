# Guía de Solución de Errores: Lenguaje para Descripción de Figuras Gráficas

Este documento describe los errores comunes que pueden surgir al trabajar con la especificación del lenguaje y cómo resolverlos. Sigue esta guía para identificar y corregir problemas en tu código.

---

## Resultado final esperado

- Entrada correcta:

    ```
    LIENZO 600 400 px .
    R 0 0 600 400 blanco .
    R 300 250 100 100 rojo .
    E 500 100 40 50 verde .
    C 425 200 40 verde .
    L 300 230 450 30 4 .
    T 10 100 12 "Este fragmento ilustra la sintaxis de nuestro lenguaje." .
    T 10 115 12 "Usa todos los comandos y figuras." .
    T 10 130 12 "Al principio se declara el lienzo" .
    T 10 145 12 "y luego varias figuras con sus atributos." .
    T 10 160 12 "Y se usa tanto literales como valores por defecto" .
    T 10 176 12 "¡El resultado esta delante tuyo!" .
    ```

## Primera iteracion (Caso base con errores)

- Entrada con errores:
  ```
    LIENZO 600 1400 px .    #Error semantico del lienzo
    R 0 0 600 400 blanco .
    R 300 250 100 100 rosa .    #Error lexico
    E 800 100 40 50 verde .     #Error semantico
    C 425 200 40 verde .       #Error semantico
    L 300 1230 1450 30 4 .        #Doble error semantico
    T 10 100 12 "Este fragmento ilustra la sintaxis de nuestro lenguaje." .
    T 10 115 a12 "Usa todos los comandos y figuras." .  #Error lexico
    T 10 130  "Al principio se declara el lienzo" 12.   #Error sintactico
    T 1000 145 12 "y luego varias figuras con sus atributos." . #Error semantico
    T 10 160 12 "Y se usa tanto literales como valores por defecto" .
    T 10 176 12 "¡El resultado esta delante tuyo! . #Error lexico
  ```
- Resultados de la ejecucion:
    ```
    $ ./main.exe < test.txt
    Error semantico: El alto del lienzo supera el maximo admisible en linea 1, columna 20

    ```

## Segunda iteracion:

- Correccion de errores:
    ```
    LIENZO 600 400 px . 
    R 0 0 600 400 blanco .
    R 300 250 100 100 rosa .    #Error lexico
    E 800 100 40 50 verde .     #Error semantico
    C 425 200 400 verde .       #Error semantico
    L 300 1230 1450 30 4 .        #Doble error semantico
    T 10 100 12 "Este fragmento ilustra la sintaxis de nuestro lenguaje." .
    T 10 115 a12 "Usa todos los comandos y figuras." .  #Error lexico
    T 10 130  "Al principio se declara el lienzo" 12.   #Error sintactico
    T 1000 145 12 "y luego varias figuras con sus atributos." . #Error semantico
    T 10 160 12 "Y se usa tanto literales como valores por defecto" .
    T 10 176 12 "¡El resultado esta delante tuyo! . #Error lexico
    ```
- Resultados de la ejecucion:
    ```
    $ ./main.exe < test.txt
    Error lexico: Secuencia de caracteres invalida en linea 3, columna 23
    ```

## Tercera iteracion:

- Correccion de errores:
    ```
    LIENZO 600 400 px .    
    R 0 0 600 400 blanco .
    R 300 250 100 100 rojo .    
    E 800 100 40 50 verde .     #Doble error semantico
    C 425 200 400 verde .       #Error semantico
    L 300 1230 1450 30 4 .        #Doble error semantico
    T 10 100 12 "Este fragmento ilustra la sintaxis de nuestro lenguaje." .
    T 10 115 a12 "Usa todos los comandos y figuras." .  #Error lexico
    T 10 130  "Al principio se declara el lienzo" 12.   #Error sintactico
    T 1000 145 12 "y luego varias figuras con sus atributos." . #Error semantico
    T 10 160 12 "Y se usa tanto literales como valores por defecto" .
    T 10 176 12 "¡El resultado esta delante tuyo! . #Error lexico
    ```
- Resultados de la ejecucion:
    ```
    $ ./main.exe < test.txt
    Error semantico: La coordenada X de la figura se encuentra por fuera del lienzo definido en linea 4, columna 7
    Error semantico: El radio del eje X de la elipse sale de los limites del lienzo definido en linea 4, columna 14
    Error semantico: El radio definido hace que el circulo salga del lienzo en linea 5, columna 11
    Error semantico: La coordenada y de la figura se encuentra por fuera del lienzo definido en linea 6, columna 7
    Error semantico: La coordenada X de la figura se encuentra por fuera del lienzo definido en linea 6, columna 17
    Error lexico: Secuencia de caracteres invalida en linea 8, columna 10
    ```

## Cuarta iteracion:

En este caso en la figura linea 4 se genera doble error semantico donde el segundo es consecuencia del primero, en cuyo caso se aconseja resolver errores por coordenadas y en una nueva iteracion verificar las dimensiones. Salvo este caso, este informe permite aprovechar para resolver los errores semanticos restantes y el error lexico causante de cortar la ejecucion.

- Correccion de errores:

    ```
    LIENZO 600 400 px .    
    R 0 0 600 400 blanco .
    R 300 250 100 100 rojo .    
    E 500 100 40 50 verde .     
    C 425 200 400 verde .       
    L 300 230 450 30 4 .        
    T 10 100 12 "Este fragmento ilustra la sintaxis de nuestro lenguaje." .
    T 10 115 12 "Usa todos los comandos y figuras." .  
    T 10 130 12 "Al principio se declara el lienzo" .   #Error sintactico
    T 1000 145 12 "y luego varias figuras con sus atributos." . #Error semantico
    T 10 160 12 "Y se usa tanto literales como valores por defecto" .
    T 10 176 12 "¡El resultado esta delante tuyo! . #Error
    ```

- Resultados de la ejecucion:
  
    ```
    $ ./main.exe < test.txt
    Error sintactico: No coinciden los tipos de token. en linea 9, columna 47
    ```

## Quinta iteracion:

- Correccion de errores:
    ```
    LIENZO 600 400 px .    
    R 0 0 600 400 blanco .
    R 300 250 100 100 rojo .    
    E 500 100 40 50 verde .     
    C 425 200 400 verde .       
    L 300 230 450 30 4 .        
    T 10 100 12 "Este fragmento ilustra la sintaxis de nuestro lenguaje." .
    T 10 115 12 "Usa todos los comandos y figuras." .  
    T 10 130 12 "Al principio se declara el lienzo".    
    T 1000 145 12 "y luego varias figuras con sus atributos." . #Error semantico
    T 10 160 12 "Y se usa tanto literales como valores por defecto" .
    T 10 176 12 "¡El resultado esta delante tuyo! . #Error
    ```
- Resultados de la ejecucion:
  
    ```
    $ ./main.exe < test.txt
    Error semantico: La coordenada X de la figura se encuentra por fuera del lienzo definido en linea 10, columna 8
    Error lexico: Secuencia de caracteres invalida en linea 12, columna 10
    ```

## Sexta iteracion:

- Correccion de errores:
    ```
    LIENZO 600 400 px .    
    R 0 0 600 400 blanco .
    R 300 250 100 100 rojo .    
    E 500 100 40 50 verde .     
    C 425 200 400 verde .       
    L 300 230 450 30 4 .        
    T 10 100 12 "Este fragmento ilustra la sintaxis de nuestro lenguaje." .
    T 10 115 12 "Usa todos los comandos y figuras." .  
    T 10 130 12 "Al principio se declara el lienzo".    
    T 10 145 12 "y luego varias figuras con sus atributos." . 
    T 10 160 12 "Y se usa tanto literales como valores por defecto" .
    T 10 176 12 "¡El resultado esta delante tuyo!" . 
    ```
- Resultados de la ejecucion:
  
    ```
    $ ./main.exe < test.txt
    <?xml version="1.0" encoding="UTF-8"?>
    <svg width="600px" height="400px" xmlns="http://www.w3.org/2000/svg">
        <rect x="0px" y="0px" width="600px" height="400px" fill="white" />
        <rect x="300px" y="250px" width="100px" height="100px" fill="red" />
        <ellipse cx="500px" cy="100px" rx="40px" ry="50px" fill="green" />
        <circle cx="425px" cy="200px" r="40px" fill="green" />
        <line x1="300px" y1="230px" x2="450px" y2="30px" stroke="black" stroke-width="4px" />  
        <text x="10px" y="100px" font-size="12px" fill="black">Este fragmento ilustra la sintaxis de nuestro lenguaje.</text>
        <text x="10px" y="115px" font-size="12px" fill="black">Usa todos los comandos y figuras.</text>
        <text x="10px" y="130px" font-size="12px" fill="black">Al principio se declara el lienzo</text>
        <text x="10px" y="145px" font-size="12px" fill="black">y luego varias figuras con sus atributos.</text>
        <text x="10px" y="160px" font-size="12px" fill="black">Y se usa tanto literales como valores por defecto</text>
        <text x="10px" y="176px" font-size="12px" fill="black">¡El resultado esta delante tuyo!</text>
    </svg>
    ```

<div style="text-align: center;">
<?xml version="1.0" encoding="UTF-8"?>
<svg width="600px" height="400px" xmlns="http://www.w3.org/2000/svg">
  <rect x="0px" y="0px" width="600px" height="400px" fill="white" />
  <rect x="300px" y="250px" width="100px" height="100px" fill="red" />
  <ellipse cx="500px" cy="100px" rx="40px" ry="50px" fill="green" />
  <circle cx="425px" cy="200px" r="40px" fill="green" />
  <line x1="300px" y1="230px" x2="450px" y2="30px" stroke="black" stroke-width="4px" />  <text x="10px" y="100px" font-size="12px" fill="black">Este fragmento ilustra la sintaxis de nuestro lenguaje.</text>
  <text x="10px" y="115px" font-size="12px" fill="black">Usa todos los comandos y figuras.</text>
  <text x="10px" y="130px" font-size="12px" fill="black">Al principio se declara el lienzo</text>
  <text x="10px" y="145px" font-size="12px" fill="black">y luego varias figuras con sus atributos.</text>
  <text x="10px" y="160px" font-size="12px" fill="black">Y se usa tanto literales como 
valores por defecto</text>
  <text x="10px" y="176px" font-size="12px" fill="black">¡El resultado esta delante tuyo!</text>
</svg>
</div>

