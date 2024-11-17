# SVGRÁFICA

## Visión del Lenguaje:
Este lenguaje ha sido diseñado como una versión reducida de SVG, con el objetivo de proporcionar una herramienta accesible y fácil de aprender para crear gráficos vectoriales. Aunque SVG en su totalidad ofrece una gran variedad de atributos y funcionalidades avanzadas, hemos optado por simplificar el conjunto de características, limitando los atributos disponibles a aquellos más esenciales y comunes.

Si bien esta simplificación implica una pérdida de expresividad y funcionalidad en comparación con el estándar completo de SVG, creemos que dicha reducción es beneficiosa para los usuarios que no requieren la complejidad total del formato original. Al reducir el número de atributos y opciones, se logra un lenguaje más fácil de aprender y usar, lo que permite a los usuarios centrarse en la creación de gráficos sin la sobrecarga de características innecesarias. Siendo util como una herramienta introductoria, ofreciendo una visión rápida y clara de lo que se puede lograr con SVG, sin la complejidad asociada con el formato completo. A continuación, se detallan los aspectos clave de esta visión:

- Nivel de complejidad de Uso:
El lenguaje debe ser fácil de aprender y entender. Cualquier usuario con conocimientos básicos de geometría y colores debe poder utilizarlo sin complicaciones.
La sintaxis debe ser clara y concisa. Por ejemplo, el uso de palabras clave como "R" para rectángulo o "C" para círculo permite que el lenguaje sea intuitivo, minimizando la necesidad de recordar palabras largas y complejas. 

- Modularidad:
Si bien el lenguaje inicialmente soportará formas básicas como rectángulos, círculos, elipses y líneas, debe ser lo suficientemente modular para que en el futuro se puedan agregar más figuras y atributos, como polígonos.
El diseño modular del lenguaje permitirá que nuevos tipos de figuras y propiedades se añadan con un mínimo esfuerzo, manteniendo la estructura original.

- Claridad y Robustez:
El lenguaje debe tener un comportamiento predecible. Los usuarios deben saber exactamente qué esperar de cada comando que ingresen.
Debe manejar errores de manera robusta, informando al usuario cuando se ingresan comandos o atributos incorrectos, sin causar fallos en la ejecución.
Para mejorar la robustez, se han definido mecanismos de verificación de sintaxis que alertan sobre entradas inválidas, al mismo tiempo que se ignoran errores menores, como espacios en blanco adicionales. El lenguaje informa al usuario de manera clara sobre cualquier error importante, permitiendo que este pueda corregirlo sin problemas.

- Comentarios
El lenguaje soporta comentarios, que permiten a los usuarios agregar notas o explicaciones en el código sin afectar la ejecución. Existen comentarios de una sola linea (se inician con `#`), útil para anotaciones breves o aclaraciones puntuales, y comentarios de multiples lineas (se inician y finalizan con `##`), permitiendo escribir comentarios más extensos o descripciones detalladas.

- Simplicidad: 
Este lenguaje ha sido desarrollado como una versión simplificada y accesible del estándar SVG, permitiendo a los usuarios crear gráficos vectoriales con una sintaxis clara y directa. Esta reducción permite un aprendizaje más rápido y una experiencia de uso más directa, evitando la sobrecarga de información innecesaria.
En resumen, el lenguaje prioriza la usabilidad y simplicidad, manteniendo un enfoque minimalista que lo hace ideal para quienes desean crear gráficos básicos sin lidiar con la complejidad completa de SVG.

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
El contenido del texto debera insertarse entre comillas simples ('').

    Regex para una cadena de caracteres:
    ```regex
    '[^']*'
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
7. COMENTARIOS
El lenguaje soporta comentarios, que no son tokens activos, pero se eliminan en la fase de análisis léxico. Los comentarios pueden ser de una sola línea o de múltiples líneas:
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
<unidad-de-traduccion> ::= <lienzo> [opt] <figura>*

<lienzo>  ::= "LIENZO" <ancho> <alto> "."
<figura> ::= <rectangulo> "."| <circulo> "."| <elipse> "."| <linea> "."| <texto> "."

<rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> <color> 
<circulo> ::= "C" <coordenada> <coordenada> <radio> <color> 
<elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> <color> 
<linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> <grosor> <color> 
<texto> ::= "T" <coordenada> <coordenada> <tamaño> <color> "\""<contenido>"\"" 

<coordenada> ::= <numero>
<ancho> ::= <numero>
<alto> ::= <numero>
<radio> ::= <numero>
<radioX> ::= <numero>
<radioY> ::= <numero>
<grosor> ::= <numero> | ε
<tamaño> ::= <numero> | ε
<numero> ::= <digito> | <digito> <numero>
<dígito> ::= "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9"
<color> ::= "rojo" | "verde" | "azul" | "amarillo" | "negro" | "blanco" | ε
<contenido> ::= <simbolo> | <contenido> <simbolo>
<simbolo> ::= "a" | "b" | "c" | ... | "z" | "A" | "B" | "C" | ... | "Z" |  "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9" | "_" | ...

```

---

## Especificación del nivel semántico mediante LN:

1. Constructo Unidad de traducción
   
   Constructo sintactico:
   ```
    <unidad-de-traduccion> ::= <lienzo> [opt] <figura>*
   ```
   Especificación del comportamiento:
    - El primer paso en la unidad de traducción es la inicialización del lienzo, lo que permite un contexto en el cual las figuras serán dibujadas.
    - En ausencia de una declaración explícita, el sistema aplica dimensiones predeterminadas al lienzo, garantizando que siempre haya un área de dibujo.
    - Después de la definición del lienzo, se puede procesar cualquier cantidad de figuras en secuencia. Cada figura será interpretada dentro del contexto del lienzo definido anteriormente. El sistema acepta una secuencia vacía de figuras (es decir, solo el lienzo) sin errores.
    - Cada figura dentro de la unidad de traducción se renderiza en el orden en que aparece, permitiendo superposición de elementos gráficos.
  
    Restricciones Semánticas:
    - Todas las figuras deben tener sus coordenadas dentro de los límites del lienzo especificado.
    - Si se inicializa el lienzo, la unidad de traducción debe contener exactamente una sola definición de LIENZO y debe estar declarada antes de dibujar cualquier otra figura. 

2. Constructo Lienzo
   
   Constructo sintactico:
   ```
    <lienzo>  ::= "LIENZO" <ancho> <alto> "."
   ```
   Especificación del comportamiento:
    - Se define el área donde se podrán dibujar las figuras. Se debe crear un lienzo con las dimensiones indicadas en ```ancho``` y ```alto```.
   
   Restricciones Semánticas:
    - Las dimensiones del lienzo deben ser apropiadas para el dispositivo o medio de visualización previsto.

3. Estructura Figura
   
   Constructo sintactico:
   ```
   <figura> ::= <rectangulo> "."| <circulo> "."| <elipse> "."| <linea> "."| <texto> "."
   ```
   Especificación del comportamiento:
   - Este constructo representa las diferentes figuras que se pueden dibujar en el lienzo. Dependiendo del tipo de figura, se seleccionará el formato adecuado para las coordenadas, dimensiones, color y otros atributos puntuales para el tipo de figura.
    
   Restricciones Semánticas:
   - Solo figuras definidas correctamente pueden ser dibujadas. Esto incluye las especificaciones correctas de coordenadas, dimensiones y color, de acuerdo con el tipo de figura
  
4. Estructura Rectangulo
   
   Constructo sintactico:
    ```
    <rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> <color> 
    ```
    Especificación del Comportamiento:
    - La instrucción R dibuja un rectángulo con las coordenadas iniciales, ancho, alto y color especificado.
    - Las coordenadas iniciales determinan la esquina superior izquierda del rectángulo.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - Las coordenadas del rectángulo junto con su ancho y alto deben asegurar que la figura no se extienda fuera de los límites del lienzo.
    - Los atributos solo pueden ser agregados si no han sido completados previamente.

5. Estructura Circulo
   
   Constructo sintactico:
   ```
    <circulo> ::= "C" <coordenada> <coordenada> <radio> <color> 
   ```
    Especificación del comportamiento:
    - Dibuja un círculo con las coordenadas dadas como centro del círculo, el radio especificado, y el color elegido.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - Los atributos solo pueden ser agregados si no han sido completados previamente.
    - El centro del círculo y su radio deben garantizar que toda la figura esté dentro de los límites del lienzo.

6. Estructura Elipse
   
   Constructo sintactico:
   ```
    <elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> <color> 
   ```
    Especificación del comportamiento:
    - Dibuja una elipse con los radios especificados (radioX y radioY) a partir de un centro dado por las coordenadas.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - Los atributos solo pueden ser agregados si no han sido completados previamente.
    - El centro de la elipse y sus radios deben garantizar que toda la figura esté dentro de los límites del lienzo.

7. Estructura Linea
   
   Constructo sintactico:
   ```
    <linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> <grosor> <color> 
   ```
   Especificación del comportamiento:
    - Dibuja una línea desde el primer par de coordenadas como inicio hasta el segundo par como final de la linea, con el grosor y color especificados.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

   Restricciones Semánticas:
    - Las coordenadas de los puntos de inicio y fin deben garantizar que toda la línea esté dentro de los límites del lienzo.
    - Los atributos solo pueden ser agregados si no han sido completados previamente.

8. Estructura Texto
   
   Constructo sintactico:
   ```
    <texto> ::= "T" <coordenada> <coordenada> <tamaño> <color> <contenido> 
   ```
    Especificación del comportamiento:
    - Dibuja un texto en la posición especificada según las coordenadas, un tamaño de letra, un color dado, y con el contenido proporcionado.
    - En caso de no especificarse un tamaño, se aplicará el tamaño por defecto "20".
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - Los atributos solo pueden ser agregados si no han sido completados previamente.
    - Las coordenadas iniciales deben garantizar que el texto comience dentro de los límites del lienzo.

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

#### Entrada: ```T 50 50 30 verde 'hola mundo' .```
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

  #### Entrada: ```T 50 50 verde 'hola mundo' .```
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