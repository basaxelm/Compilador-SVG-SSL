# Visión del Lenguaje:
El lenguaje diseñado para la conversión de texto a SVG tiene como propósito ser accesible y eficiente para usuarios que desean describir figuras geométricas de manera sencilla, sin necesidad de conocimientos avanzados en SVG. El enfoque principal está en la facilidad de uso. A continuación, se detallan los aspectos clave de esta visión:

- Facilidad de Uso:
El lenguaje debe ser fácil de aprender y entender. Cualquier usuario con conocimientos básicos de geometría y colores debe poder utilizarlo sin complicaciones.
La sintaxis debe ser clara y concisa. Las palabras clave como "R" para rectángulo o "C" para círculo permiten que el lenguaje sea intuitivo, con comandos simples para definir figuras geométricas.
Debe tolerar ciertos errores menores como espacios adicionales o saltos de línea, sin que esto afecte la generación del SVG.

- Modularidad:
Si bien el lenguaje inicialmente soportará formas básicas como rectángulos, círculos, elipses y líneas, debe ser lo suficientemente modular para que en el futuro se puedan agregar más figuras y atributos, como polígonos.
El diseño modular del lenguaje permitirá que nuevos tipos de figuras y propiedades se añadan con un mínimo esfuerzo, manteniendo la estructura original.

- Claridad y Robustez:
El lenguaje debe tener un comportamiento predecible. Los usuarios deben saber exactamente qué esperar de cada comando que ingresen.
Debe manejar errores de manera robusta, informando al usuario cuando se ingresan comandos o atributos incorrectos, sin causar fallos en la ejecución.

- Compatibilidad con SVG:
El lenguaje debe traducir de manera precisa las descripciones geométricas a código SVG válido, garantizando que los archivos generados sean compatibles con cualquier visualizador SVG.

---

# Léxico (definido con REGEX):
El léxico del lenguaje define los tokens que se aceptarán en las entradas. Los tokens principales corresponden a figuras geométricas, coordenadas, tamaños y colores. A continuación se presenta la especificación léxica utilizando expresiones regulares:

1. Tokens de Figuras:
El lenguaje acepta cuatro tipos de figuras: rectángulo, círculo, elipse y línea, representados por una letra específica:
   - R → Rectángulo
   - C → Círculo
   - E → Elipse
   - L → Línea
  
    Regex:
    ```regex
    (R|C|E|L)
    ```
2. Coordenadas y Tamaños:
Los valores para las coordenadas (X, Y), tamaños (ancho, alto), y radios se representan por números enteros.

    Regex para un número entero:
    ```regex
    \d+
    ```
3. Colores:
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
4. Espacios y Separadores:
Se permite cualquier cantidad de espacios en blanco (incluyendo tabs y saltos de línea) entre los tokens, los cuales serán ignorados.

    Regex para espacios opcionales:
    ```regex
    \s*
    ```
5. Ejemplo de una expresión completa

    - Rectángulo (R): Para un rectángulo, se espera el formato ```R <x> <y> <ancho> <alto> <color>```

        Regex:
        ```regex
        R\s+\d+\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)
        ```

    - Círculo (C): Un círculo tiene el formato ```C <x> <y> <radio> <color>```

        Regex:
        ```regex
        C\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)
        ```

    - Elipse (E): La elipse sigue el formato ```E <x> <y> <radioX> <radioY> <color>```

        Regex:
        ```regex
        E\s+\d+\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)
        ```

    - Línea (L): La línea tiene el formato ```L <x1> <y1> <x2> <y2> <grosor> <color>```

        Regex:
        ```regex
        L\s+\d+\s+\d+\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)
        ```

---

# Sintaxis
```C
<programa> ::= <figura>*
<figura> ::= <rectangulo> | <circulo> | <elipse> | <linea>
<rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> <color>
<circulo> ::= "C" <coordenada> <coordenada> <radio> <color>
<elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> <color>
<linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> <grosor> <color>
<coordenada> ::= <numero>
<ancho> ::= <numero>
<alto> ::= <numero>
<radio> ::= <numero>
<radioX> ::= <numero>
<radioY> ::= <numero>
<grosor> ::= <numero>
<numero> ::= [0-9]+
<color> ::= "rojo" | "verde" | "azul" | "amarillo" | "negro" | "blanco"
```

---

# Restricción Semántica:
Las restricciones semánticas en este lenguaje están diseñadas para garantizar que los comandos ingresados por el usuario sean válidos en términos de significado y que las instrucciones proporcionadas generen los elementos SVG correctos. A continuación se detallan las principales restricciones semánticas:

- Compatibilidad de Tipos en Atributos: Cada figura tiene atributos específicos (como posiciones, tamaños y colores) que deben ser compatibles con su tipo. Por ejemplo, una figura tipo "rectángulo" (r) no puede aceptar atributos destinados a una elipse (e) como radios. Si los atributos no coinciden con el tipo de figura, se deberá lanzar un error semántico.
  - Ejemplo:
    - Correcto: ```r 10 20 30 40 rojo```
    - Incorrecto: ```r 10 20 30 azul``` (faltan dimensiones)
  
- Número y Orden de Argumentos: Cada figura espera un número específico de argumentos en un orden determinado. Si el número de argumentos es incorrecto o si están fuera de orden, el sistema lanzará un error semántico.
  - Ejemplo:
    - Correcto para un rectángulo: ```r 10 20 30 40 rojo```
    - Incorrecto: ```r 10 20 rojo 30 40``` (el color está en una posición incorrecta).
  
- Única Declaración de Atributo: No se permite declarar el mismo atributo más de una vez en una misma figura. En caso de repetición, se considerará un error semántico.
    - Ejemplo:
      - Incorrecto: ```r 10 20 30 40 rojo 30``` (el ancho está declarado dos veces).

- Valores por Defecto: Algunos atributos pueden ser opcionales y, en caso de no especificarse, tomarán un valor por defecto. Por ejemplo, si no se define un color, la figura será generada con un color negro por defecto.
    - Ejemplo:
        - Correcto: ```r 10 20 30 40``` (color por defecto: negro)

- Manejo de Espacios:
Se permiten múltiples espacios o tabs entre los tokens, que deben ser ignorados durante la interpretación semántica del comando.
    Ejemplo: ```r 10 20  30 40 rojo``` es semánticamente válido.

- Errores Semánticos: Si hay inconsistencias entre los valores de los atributos (por ejemplo, un radio negativo o una altura cero), se generará un error semántico. El programa debe garantizar que todas las figuras generadas sean válidas.
    - Ejemplo:
        - Incorrecto: ```c -10 20 30 azul``` (radio negativo no es válido).

- Inmutabilidad de Atributos:
Una vez procesado un atributo en una figura, no puede ser modificado dentro de esa misma instrucción. Si el usuario intenta modificar un atributo ya procesado, el sistema deberá lanzar un error semántico.
    - Ejemplo:
      - Incorrecto: ```r 10 20 30 40 rojo 50``` (intento de cambiar ancho después de definirlo).

---

# Semántica
La semántica del lenguaje define el comportamiento de los comandos y la manera en que estos generan elementos gráficos SVG. Cada comando se interpreta y se transforma en una figura SVG válida, respetando las reglas de interpretación que se detallan a continuación.

Comportamiento General:
- Inicio del Programa: El programa comienza leyendo los comandos desde la entrada estándar (stdin), línea por línea.
Cada línea contiene un comando que representa la creación de una figura, junto con sus atributos.
Los comandos válidos son procesados inmediatamente y transformados en su equivalente SVG, que se imprime en la salida estándar (stdout).

- Procesamiento de Comandos: Cada comando sigue un formato específico y es procesado según el tipo de figura que define. Los tipos de figura soportados incluyen:
  - r para rectángulos
  - c para círculos
  - e para elipses
  - l para líneas
  
  Si el comando no coincide con ninguno de estos tipos, se muestra un mensaje de error indicando que el comando es inválido.

- Interpretación de Atributos: Los atributos de cada figura son interpretados según su tipo. Los atributos incluyen coordenadas (posición), dimensiones (ancho, alto, radio, etc.), color de relleno y grosor de línea (en el caso de las líneas).

  Ejemplo de comportamiento: ```r 10 20 30 40 rojo``` se interpreta como un rectángulo (```<rect>```) con las coordenadas (10, 20), un ancho de 30, un alto de 40, y color de relleno rojo.
  
  Resultado esperado en SVG:
    ```SVG
    <rect x="10" y="20" width="30" height="40" fill="red" />
    ```

- Conversión de Colores: Los colores ingresados como nombres en español (rojo, verde, azul, etc.) se convierten automáticamente a sus equivalentes en inglés para SVG (red, green, blue, etc.).
Si se ingresa un color no reconocido, se asigna el color negro (black) por defecto.

- Generación de Elementos SVG: Cada comando genera un elemento SVG con los atributos especificados.
    - Ejemplo:
        - Comando: ```c 50 50 20 azul```
    - Resultado SVG:
        ```SVG
        <circle cx="50" cy="50" r="20" fill="blue" />
        ```

- Comportamiento de Figuras:
    - Rectángulo (r): Se representa como ```<rect>```. Requiere los atributos: x, y (coordenadas), width (ancho), height (alto), y fill (color).
      - Ejemplo: ```r 10 20 30 40 verde```
      - Resultado:
        ```SVG
        <rect x="10" y="20" width="30" height="40" fill="green" />
        ```
    - Círculo (c): Se representa como ```<circle>```. Requiere los atributos: cx, cy (coordenadas del centro), r (radio), y fill (color).
        - Ejemplo: ```c 50 50 20 azul```
        - Resultado:
            ```SVG
            <circle cx="50" cy="50" r="20" fill="blue" />
            ```
    - Elipse (e): Se representa como ```<ellipse>```. Requiere los atributos: cx, cy (coordenadas del centro), rx (radio horizontal), ry (radio vertical), y fill (color).
        - Ejemplo: ```e 50 50 30 20 rojo```
        - Resultado:
            ```SVG
            <ellipse cx="50" cy="50" rx="30" ry="20" fill="red" />
            ```
  - Línea (l): Se representa como ```<line>```. Requiere los atributos: x1, y1 (coordenadas de inicio), x2, y2 (coordenadas de fin), stroke (color del trazo), y stroke-width (grosor de la línea).
    - Ejemplo: ```l 10 10 50 50 negro 2```
    - Resultado:
        ```SVG
        <line x1="10" y1="10" x2="50" y2="50" stroke="black" stroke-width="2" />
        ```
- Manejo de Errores: Si los atributos de una figura están incompletos o mal formados, se mostrará un mensaje de error indicando que los atributos no son válidos.
    - Ejemplo de error:
      - Comando: ```r 10 20 azul```
      - Resultado: Los atributos ingresados no son válidos
- Valores por Defecto: Si algún atributo no es proporcionado (como el color), el programa asigna un valor por defecto.
El color por defecto es negro (black) si no se especifica ninguno.
    - Ejemplo:
        - Comando: ```r 10 20 30 40```
        - Resultado SVG:
            ```SVG
            <rect x="10" y="20" width="30" height="40" fill="black" />
            ```
- Ignorar Caracteres Innecesarios: Los espacios en blanco adicionales entre los tokens o las líneas vacías son ignorados. El programa procesa solamente los tokens válidos.
    - Ejemplo: ```r 10 20 30 40 rojo``` se procesa correctamente como:
        ```SVG
        <rect x="10" y="20" width="30" height="40" fill="red" />
        ```
- Orden de Ejecución: Los comandos son procesados en el orden en que se ingresan. Cada comando genera un elemento SVG en el mismo orden en que fue recibido.
El programa no guarda un estado global de las figuras generadas anteriormente, por lo que cada comando es independiente.
- Finalización del Programa: El programa continúa leyendo y procesando comandos hasta que se alcanza el final de la entrada estándar (EOF). Una vez que esto ocurre, el programa termina.

---

# Ejemplos de Uso

### 1. Crear un Rectángulo
Para crear un rectángulo, debes ingresar un comando en el formato `r x y ancho alto color`.

#### Entrada: ```r 10 20 100 50 rojo```

#### Salida en SVG:
```xml
<rect x="10" y="20" width="100" height="50" fill="red" />
```

### 2. Crear un Círculo
El comando para crear un círculo tiene el formato ```c cx cy radio color```.

#### Entrada: ```c 50 50 25 azul```
#### Salida en SVG:
```xml
<circle cx="50" cy="50" r="25" fill="blue" />
```

### 3. Crear una Elipse
Para generar una elipse, el formato del comando es ```e cx cy radioX radioY color```.

#### Entrada: ```e 75 75 50 25 verde```
#### Salida en SVG:
```xml
<ellipse cx="75" cy="75" rx="50" ry="25" fill="green" />
```

### 4. Crear una Línea
El formato para crear una línea es ```l x1 y1 x2 y2 color grosor```.

#### Entrada: ```l 10 10 100 100 negro 2```
#### Salida: 
```xml
<line x1="10" y1="10" x2="100" y2="100" stroke="black" stroke-width="2" />
```

### 5. Uso de Valores por Defecto
Si no se especifica un color, el sistema asigna el color negro por defecto.

#### Entrada: ```r 20 30 80 40```
#### Salida:
```xml
<rect x="20" y="30" width="80" height="40" fill="black" />
```

### 6. Manejo de Errores
Si el número de parámetros es incorrecto o si los valores no son válidos, se mostrará un mensaje de error.

#### Entrada: ```r 10 20 30 azul```
#### Salida: "Los atributos ingresados no son válidos"

### 7. Comando con Espacios Adicionales
Los espacios adicionales entre los parámetros no afectan el procesamiento del comando.

#### Entrada: 
```c
r    10   20    100   50    rojo
```

#### Salida:
```xml
<rect x="10" y="20" width="100" height="50" fill="red" />
```


