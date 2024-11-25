# SVGRÁFICA

## Visión del Lenguaje:
SVGRÁFICA es un lenguaje de programación en español diseñado como una versión simplificada de SVG, enfocado en la creación de gráficos vectoriales básicos. Su sintaxis intuitiva y completamente en español facilita la creación de formas geométricas como rectángulos, círculos, elipses y líneas, con una curva de aprendizaje mínima. El lenguaje prioriza la simplicidad y claridad, permitiendo el uso de comentarios de una o múltiples líneas, mientras mantiene una estructura modular que facilita futuras expansiones. Su diseño robusto proporciona mensajes de error claros y un comportamiento predecible, perfecto para quienes quieren hacer gráficos simples sin complicarse con el SVG estándar.

---

## Programas Ejemplos:
### Ejemplo mínimo:
##### Entrada: ```R 10 20 100 50 rojo .```

##### Salida en SVG:
```xml
<svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <rect x="10" y="20" width="100" height="50" fill="red" />
</svg>
```

### Ejemplo que demuestre todas las características del lenguaje:
![SVGrafica](https://imgur.com/MsT99IX.png)
> [Se puede ver el diseño original en este enlace](https://richardeng.medium.com/syntax-on-a-post-card-cb6d85fabf88)

## Especificación del nivel Léxico mediante Regex:
El léxico del lenguaje define los tokens que se aceptarán en las entradas. Cada uno de estos elementos, conocidos como tokens, es esencial para la interpretación y ejecución de instrucciones dentro del lenguaje. A continuación, se describen los tipos de tokens que se utilizarán:

  -  *figura*
  -  *constante*
  -  *literal-texto*
  -  *color*
  -  *delimitador*
  -  *unidad*
  -  *palabra-clave*
 
En conjunto, estos tokens forman la base del lenguaje, permitiendo una construcción clara y estructurada de instrucciones para generar gráficos SVG de manera intuitiva. A continuación se presentan los tokens utilizando expresiones regulares:

1. FIGURA:
El lenguaje acepta cuatro tipos de figuras: rectángulo, círculo, elipse y línea, representados por una letra específica:
   - R → Rectángulo
   - C → Círculo
   - E → Elipse
   - L → Línea
   - T → Texto
  
    Regex:
    ```regex
    (R|C|E|L|T)
    ```
2. CONSTANTE:
Los valores para las coordenadas (X, Y), tamaños (ancho, alto), tamaños fuentes (para texto) y radios se representan por números enteros.

    Regex para un número entero:
    ```regex
    [0-9]+
    ```
3. LITERAL_TEXTO:
El contenido del texto debera insertarse entre comillas dobles (" ").

    Regex para una cadena de caracteres:
    ```regex
    "[^"]*"
    ```
4. COLOR:
Los colores aceptados en el lenguaje se limitan a un conjunto predefinido de nombres de colores en español:
    - rojo → red
    - verde → green
    - azul → blue
    - amarillo → yellow
    - negro → black
    - blanco → white

    Regex para colores:
    ```regex
    (rojo|verde|azul|amarillo|negro|blanco)
    ```
5. DELIMITADOR
Indica el fin de una instrucción o declaración dentro del programa.

    Regex para el delimitador
    ```regex
    \.
    ```
6. PALABRA_CLAVE
Las palabras clave son términos especiales en nuestro lenguaje, como 'LIENZO', que se utiliza para definir las dimensiones del lienzo o área de visualización en la que se dibujarán las figuras.

    Regex para palabras clave:
    ```regex
    (LIENZO)
    ```
7. UNIDAD
Esta unidad se aplicará a todas las dimensiones del programa: tanto al tamaño del lienzo como a todas las medidas de las figuras (posiciones, tamaños, radios, etc.)

    Regex para unidades:
    ```regex
    (cm|in|porc|px)
    ```
8.  COMENTARIOS
El lenguaje soporta comentarios, que no son tokens activos, pero se ignoran en la fase de análisis léxico. Los comentarios pueden ser de una sola línea o de múltiples líneas:
   - Comentarios de una sola línea: Comienzan con # y terminan al final de la línea:
    
        Regex para comentarios de una sola línea:
        ```regex
        \#.*
        ```
   - Comentarios de múltiples líneas: Comienzan con ## y terminan con ##.
        
        Regex para comentarios de múltiples líneas:
        ```regex
        \#\#(.|\n)*?\#\#
        ```
---

## Especificación del nivel Sintáctico mediante BNF
```C
<unidad-de-traduccion> ::= [opt <lienzo>] <figura>*

<lienzo>  ::= "LIENZO" <ancho> <alto> <unidad> "."
<figura> ::= <rectangulo> "."| <circulo> "."| <elipse> "."| <linea> "."| <texto> "."

<rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> [opt <color>] 
<circulo> ::= "C" <coordenada> <coordenada> <radio> [opt <color>] 
<elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> [opt <color>] 
<linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> [opt <grosor>] [opt <color>] 
<texto> ::= "T" <coordenada> <coordenada> [opt <tamaño>] [opt <color>] "\""<contenido>"\"" 

<coordenada> ::= <numero>
<ancho> ::= <numero>
<alto> ::= <numero>
<radio> ::= <numero>
<radioX> ::= <numero>
<radioY> ::= <numero>
<grosor> ::= <numero>
<tamaño> ::= <numero>
<numero> ::= <digito> | <digito> <numero>
<dígito> ::= "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9"
<color> ::= "rojo" | "verde" | "azul" | "amarillo" | "negro" | "blanco"
<unidad> ::= "cm" | "in" | "porc" | "px"
<contenido> ::= <simbolo> | <contenido> <simbolo>
<simbolo> ::= "a" | "b" | "c" | ... | "z" | "A" | "B" | "C" | ... | "Z" |  "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9" | "_" | ...

```

---

## Especificación del nivel Semántico mediante LN:

1. Constructo Unidad de traducción
   
   Constructo sintactico:
   ```
    <unidad-de-traduccion> ::= <lienzo> [opt] <figura>*
   ```
   Especificación del comportamiento:
    - Representa el programa completo que será traducido a SVG.
    - Si se especifica un lienzo (LIENZO), define las dimensiones del área de dibujo.
    - Si no se especifica un lienzo, se utilizan dimensiones predeterminadas (en este caso uno con dimensiones default de 200x200).
    - Cada figura dentro de la unidad de traducción se renderiza en el orden en que aparece, permitiendo superposición de elementos gráficos.
  
    Restricciones Semánticas:
    - Todas las figuras deben estar completamente dentro de los límites del lienzo definido. 

2. Constructo Lienzo
   
   Constructo sintactico:
   ```
    <lienzo>  ::= "LIENZO" <ancho> <alto> "."
   ```
   Especificación del comportamiento:
    - Define las dimensiones del lienzo donde se dibujarán las figuras.
    - Las dimensiones del lienzo se establecen con el ancho (```<ancho>```) y alto (```<alto>```) especificados.
   
   Restricciones Semánticas:
    - Un lienzo se considera válido si sus medidas ```<ancho>``` y ```<alto>``` no superan los valores límite preestablecidos.

3. Estructura Figura
   
   Constructo sintactico:
   ```
   <figura> ::= <rectangulo> "."| <circulo> "."| <elipse> "."| <linea> "."| <texto> "."
   ```
   Especificación del comportamiento:
   - Cada figura representa un elemento gráfico que se dibujará en el lienzo. 
   - El punto (```.```) indica el final de la definición de una figura.
    
   Restricciones Semánticas:
   - Cada figura se rellena con el ```<color>``` especificado; si no se proporciona, el color predeterminado es negro.
  
4. Estructura Rectangulo
   
   Constructo sintactico:
    ```
    <rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> <color> 
    ```
    Especificación del Comportamiento:
    - Dibuja un rectángulo con las coordenadas iniciales (x, y), donde ```x``` es la primera coordenada e ```y``` es la segunda.
    - Las coordenadas iniciales determinan la esquina superior izquierda del rectángulo.
    - El rectángulo tiene un ancho de ```<ancho>``` y una altura de ```<alto>```

    Restricciones Semánticas:
    - N/A

5. Estructura Circulo
   
   Constructo sintactico:
   ```
    <circulo> ::= "C" <coordenada> <coordenada> <radio> <color> 
   ```
    Especificación del comportamiento:
    - Dibuja un círculo con las coordenadas dadas (x, y) como centro del círculo, con ```x``` como la primera ```<coordenada>``` e ```y``` como la segunda.
    - El círculo tiene un radio radio de ```<radio>```.

    Restricciones Semánticas:
    - N/A

6. Estructura Elipse
   
   Constructo sintactico:
   ```
    <elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> <color> 
   ```
    Especificación del comportamiento:
    - Dibuja una elipse en el lienzo y el centro de la elipse está en las coordenadas (x, y), donde ```x``` es la primera ```<coordenada>``` e ```y``` es la segunda.
    - La elipse tiene un radio horizontal de ```<radioX>``` y un radio vertical de ```<radioY>```.

    Restricciones Semánticas:
    - N/A

7. Estructura Linea
   
   Constructo sintactico:
   ```
    <linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> <grosor> <color> 
   ```
   Especificación del comportamiento:
    - Dibuja una línea que comienza en el punto (x1, y1) y termina en el punto (x2, y2), con ```x1```, ```y1```, ```x2```, ```y2``` como las cuatro ```<coordenada>``` en orden.

   Restricciones Semánticas:
    - El grosor de la línea es ```<grosor>```; si no se proporciona, el valor predeterminado es 1.

8. Estructura Texto
   
   Constructo sintactico:
   ```
    <texto> ::= "T" <coordenada> <coordenada> <tamaño> <color> <contenido> 
   ```
    Especificación del comportamiento:
    - Dibuja un texto en las coordenadas (x, y), con ```x``` como la primera ```<coordenada>``` e ```y``` como la segunda. 
    - El tamaño de la fuente es ```<tamaño>```; si no se proporciona, el tamaño predeterminado es 20.
    - El contenido del texto es ```<contenido>```, que se encierra entre comillas dobles.

    Restricciones Semánticas:
    - N/A

---

## Más ejemplos de uso

### 1. Crear un Rectángulo
Para crear un rectángulo, debes ingresar un comando en el formato `R x y ancho alto color .`.

#### Entrada: ```R 10 20 100 50 rojo .```

#### Salida en SVG:
```xml
<svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <rect x="10" y="20" width="100" height="50" fill="red" />
</svg>
```

### 2. Crear un Círculo
El comando para crear un círculo tiene el formato ```C cx cy radio color .```.

#### Entrada: ```C 50 50 25 azul .```
#### Salida en SVG:
```xml
<svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <circle cx="50" cy="50" r="25" fill="blue" />
</svg>
```

### 3. Crear una Elipse
Para generar una elipse, el formato del comando es ```E cx cy radioX radioY color .```.

#### Entrada: ```E 75 75 50 25 verde .```
#### Salida en SVG:
```xml
<svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <ellipse cx="75" cy="75" rx="50" ry="25" fill="green" />
</svg>
```

### 4. Crear una Línea
El formato para crear una línea es ```L x1 y1 x2 y2 color grosor .```.

#### Entrada: ```L 10 10 100 100 negro 2 .```
#### Salida: 
```xml
<svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <line x1="10" y1="10" x2="100" y2="100" stroke="black" stroke-width="2" />
</svg>
```

### 5. Crear un texto
El formato para crear un texto es ```T x y tamaño color contenido .```.

#### Entrada: ```T 50 50 30 verde "hola mundo" .```
#### Salida: 
```xml
<svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <text x="50" y="50" font-size="30" color="green" >hola mundo</text>
</svg>
```

### 5. Uso de Valores por Defecto

#### 5.1 Color por defecto
  Si no se especifica un color, el sistema asigna el color negro por defecto.

  #### Entrada: ```R 20 30 80 40 .```
  #### Salida:
  ```xml
  <svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <rect x="20" y="30" width="80" height="40" fill="black" />
  </svg>
  ```

#### 5.2 Tamaño por defecto
  Al utilizar texto, si no se especifica un tamaño, el sistema asigna el tamaño 20 por defecto.

  #### Entrada: ```T 50 50 verde "hola mundo" .```
  #### Salida:
  ```xml
  <svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <text x="50" y="50" font-size="20" color="green">hola mundo</text>
  </svg>
  ```

### 6. Manejo de Errores
Si el número de parámetros es incorrecto o si los valores no son válidos, se mostrará un mensaje de error.

#### Entrada: ```R 10 20 30 azul .```
#### Salida: "Los atributos ingresados no son válidos o no coinciden con el número esperado"

### 7. Comando con Espacios Adicionales
Los espacios adicionales entre los parámetros no afectan el procesamiento del comando.

#### Entrada: ```R    10   20    100   50    rojo .```

#### Salida:
```xml
<svg width="200" height="200" xmlns="http://www.w3.org/2000/svg">
    <rect x="10" y="20" width="100" height="50" fill="red" />
</svg>
```