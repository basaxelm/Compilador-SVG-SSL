# Visión del Lenguaje:
El lenguaje diseñado esta enfocado en ser eficiente en terminos de compilacion, por el lado del usuario que desee describir figuras geométricas de manera sencilla, se espera que el mismo tenga conocimiento sobre el funcionamiento del mismo, por lo cual es recomendable leer la presente especificacion. A continuación, se detallan los aspectos clave de esta visión:

- Nivel de complejidad de Uso:
El lenguaje debe ser fácil de aprender y entender. Cualquier usuario con conocimientos básicos de geometría y colores debe poder utilizarlo sin complicaciones.
La sintaxis debe ser clara y concisa.  La sintaxis ha sido diseñada para ser clara y concisa. Por ejemplo, el uso de palabras clave como "R" para rectángulo o "C" para círculo permite que el lenguaje sea intuitivo, minimizando la necesidad de recordar palabras largas y complejas. 
Aunque simple, el lenguaje requiere que el usuario conozca la cantidad de atributos que debe proveer para cada figura y el orden de los mismos, lo cual representa la principal complejidad. Por ejemplo, un rectángulo necesita coordenadas X, Y, ancho, alto y color en ese orden específico. Sin embargo, el lenguaje tolera errores menores como espacios adicionales o saltos de línea innecesarios, lo que le otorga flexibilidad en su uso.

- Modularidad:
Si bien el lenguaje inicialmente soportará formas básicas como rectángulos, círculos, elipses y líneas, debe ser lo suficientemente modular para que en el futuro se puedan agregar más figuras y atributos, como polígonos.
El diseño modular del lenguaje permitirá que nuevos tipos de figuras y propiedades se añadan con un mínimo esfuerzo, manteniendo la estructura original.
Además, el lenguaje permite la reutilización de figuras mediante el uso de referencias y bases. Las bases permiten definir figuras incompletas que pueden ser reutilizadas posteriormente con valores faltantes, promoviendo la economía de código y la reutilización efectiva.

- Claridad y Robustez:
El lenguaje debe tener un comportamiento predecible. Los usuarios deben saber exactamente qué esperar de cada comando que ingresen.
Debe manejar errores de manera robusta, informando al usuario cuando se ingresan comandos o atributos incorrectos, sin causar fallos en la ejecución.
Para mejorar la robustez, se han definido mecanismos de verificación de sintaxis que alertan sobre entradas inválidas, al mismo tiempo que se ignoran errores menores, como espacios en blanco adicionales. El lenguaje informa al usuario de manera clara sobre cualquier error importante, permitiendo que este pueda corregirlo sin problemas.

---

# Léxico (definido con REGEX):
El léxico del lenguaje define los tokens que se aceptarán en las entradas. Los tokens principales corresponden a figuras geométricas, coordenadas, tamaños y colores. A continuación se presenta la especificación léxica utilizando expresiones regulares:

1. Tokens de Figuras:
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
2. Coordenadas, Tamaños y Contenido:
Los valores para las coordenadas (X, Y), tamaños (ancho, alto), tamaños fuentes (para texto) y radios se representan por números enteros.

    Regex para un número entero:
    ```regex
    \d+
    ```
Asi mismo el contenido del texto debera insertarse entre comillas ("").

    Regex para una cadena de caracteres:
    ```regex
    \".*\"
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
5. Declaracion de bases:
Las figuras base permiten definir una figura con valores faltantes, representados por un guion bajo ("_"). Las bases utilizan el mismo formato que las figuras normales, pero pueden tener atributos faltantes.
De esta forma se busca evitar la repeticion de codigo, por medio de la reutilizacion del mismo.

    Regec para la declaracion:
    ```regex
    \*\w+
    ```
7. Referencias: 
Las referencias permiten reutilizar figuras previamente definidas. Utilizan el identificador "&" seguido de un nombre y la figura asociada. 
Esto permite evitar la repeticion de codigo, dado que es posible referenciar este tipo de figura a muchas otras con una sola declaracion.
    Regec para declaracion:
    ```regex
    \&\w+
    ```

8. Al final de cada declaracion se debera indicar la finalizacion del mismo con un punto ".".
   
   Regex para finalizacion de sentencia:
    ```regex
    \.
    ```

9.  Ejemplo de una expresión completa

    - Rectángulo (R): Para un rectángulo, se espera el formato ```R <x> <y> <ancho> <alto> <color> "."```

        Regex:
        ```regex
        R\s+\d+\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)\s+\.
        ```

    - Círculo (C): Un círculo tiene el formato ```C <x> <y> <radio> <color> "."```

        Regex:
        ```regex
        C\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)\s+\.
        ```

    - Elipse (E): La elipse sigue el formato ```E <x> <y> <radioX> <radioY> <color> "."```

        Regex:
        ```regex
        E\s+\d+\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)\s+\.
        ```

    - Línea (L): La línea tiene el formato ```L <x1> <y1> <x2> <y2> <grosor> <color> "."```

        Regex:
        ```regex
        L\s+\d+\s+\d+\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)\s+\.
        ```

    - Texto (T): El texto tiene el formato ```T <x1> <y1> <fuente> <color> <contenido> "."```

        Regex:
        ```regex
        T\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)\s+\".*\"\s+\.
        ```
    - Base (R): La linea tiene el formato ```"*" <id_base> <atributo_faltante>* "."```
        
        Regex:
        ```regex
        \*\w+\s+R\s+(_|\d+)\s+(_|\d+)\s+(_|\d+)\s+(_|\d+)\s+(rojo|verde|azul|amarillo|negro|blanco)\s+\.
        ```

    - Referencias (R): La linea tiene el formato ```"&" <id_ref> <figura> "."```
  
        Regex:
        ```regex
        \&\w+\s+\R\s+\d+\s+\d+\s+\d+\s+\d+\s+(rojo|verde|azul|amarillo|negro|blanco)\s+\.
        ```

---

# Sintaxis
```C
<programa> ::= <declaracion_figura>* | <base>* | <referencias>*

<referencia> ::= "&" <id_ref> <figura>
<id_ref> ::= [a-z][A-Z0-9]*
<base> ::= "*" <id_base> <figura_base>
<id_base> ::= [a-z][A-Z0-9]*

<declaracion_figura> ::= <figura> | <uso_base>
<figura> ::= <rectangulo> | <circulo> | <elipse> | <linea> | <texto>
<rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> <color> <id_ref>* "."
<circulo> ::= "C" <coordenada> <coordenada> <radio> <color> <id_ref>* "."
<elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> <color> <id_ref>* "."
<linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> <grosor> <color> <id_ref>* "."
<texto> ::= "T" <coordenada> <coordenada> <fuente> <color> <contenido> <id_ref>* "."

<uso_base> ::= <id_base> <atributo_faltante>* <id_ref>* "."
<figura_base> ::= <rectangulo_base> | <circulo_base> | <elipse_base> | <linea_base> |<texto_base>
<rectangulo_base> ::= "R" <coordenada_o_faltante> <coordenada_o_faltante> <ancho_o_faltante> <alto_o_faltante> <color_o_faltante> "."
<circulo_base> ::= "C" <coordenada_o_faltante> <coordenada_o_faltante> <radio_o_faltante> <color_o_faltante> "."
<elipse_base> ::= "E" <coordenada_o_faltante> <coordenada_o_faltante> <radiox_o_faltante> <radioy_o_faltante> <color_o_faltante> "."
<linea_base> ::= "L" <coordenada_o_faltante> <coordenada_o_faltante> <coordenada_o_faltante> <coordenada_o_faltante> <grosor_o_faltante> <color_o_faltante> "."
<texto_base> ::= "T" <coordenada_o_faltante> <coordenada_o_faltante> <fuente_o_faltante> <color_o_faltante> <contenido_o_faltante> "."

<atributo_faltante> ::= <coordenada>|<ancho>|<alto>|<radio>|<radioX>|<radioY>|<grosor>|<fuente>|<color>|<contenido>
<coordenada_o_faltante> ::= "_" | <coordenada>
<ancho_o_faltante> ::= "_" | <ancho>
<alto_o_faltante> ::= "_" | <alto>
<radio_o_faltante> ::= "_" | <radio>
<radioX_o_faltante> ::= "_" | <radiox>
<radioY_o_faltante> ::= "_" | <radioy>
<grosor_o_faltante> ::= "_" | <grosor>
<fuente_o_faltante> ::= "_" | <fuente>
<color_o_faltante> ::= "_" | <color>
<contenido_o_faltante> ::= "_" | <contenido>
<coordenada> ::= <numero>
<ancho> ::= <numero>
<alto> ::= <numero>
<radio> ::= <numero>
<radioX> ::= <numero>
<radioY> ::= <numero>
<grosor> ::= <numero>
<fuente> ::= <numero>
<numero> ::= [0-9]+
<color> ::= "rojo" | "verde" | "azul" | "amarillo" | "negro" | "blanco"
<contenido> ::= '"' [a-zA-Z0-9,.!? ]+ '"'
```

---

# Restricción Semántica:
Las restricciones semánticas en este lenguaje están diseñadas para garantizar que los comandos ingresados por el usuario sean válidos en términos de significado y que las instrucciones proporcionadas generen los elementos SVG correctos. A continuación se detallan las principales restricciones semánticas:

- Compatibilidad de Tipos en Atributos: Cada figura tiene atributos específicos (como posiciones, tamaños y colores) que deben ser compatibles con su tipo. Por ejemplo, una figura tipo "rectángulo" (r) no puede aceptar atributos destinados a una elipse (e) como radios. Si los atributos no coinciden con el tipo de figura, se deberá lanzar un error semántico.
  - Ejemplo:
    - Correcto: ```R 10 20 30 40 rojo.```
    - Incorrecto: ```R 10 20 30 azul.``` (faltan dimensiones)
  
- Número y Orden de Argumentos: Cada figura espera un número específico de argumentos en un orden determinado. Si el número de argumentos es incorrecto o si están fuera de orden, el sistema lanzará un error semántico.
  - Ejemplo:
    - Correcto para un rectángulo: ```R 10 20 30 40 rojo.```
    - Incorrecto: ```R 10 20 rojo 30 40.``` (el color está en una posición incorrecta).
  
- Única Declaración de Atributo: No se permite declarar el mismo atributo más de una vez en una misma figura. En caso de repetición, se considerará un error semántico.
    - Ejemplo:
      - Incorrecto: ```R 10 20 30 40 rojo 30.``` (el ancho está declarado dos veces).

- Valores por Defecto: Algunos atributos pueden ser opcionales y, en caso de no especificarse, tomarán un valor por defecto. Por ejemplo, si no se define un color, la figura será generada con un color negro por defecto.
    - Ejemplo:
        - Correcto: ```R 10 20 30 40.``` (color por defecto: negro)

- Manejo de Espacios:
Se permiten múltiples espacios o tabs entre los tokens, que deben ser ignorados durante la interpretación semántica del comando.
    Ejemplo: ```R 10 20  30 40 rojo.``` es semánticamente válido.

- Errores Semánticos: Si hay inconsistencias entre los valores de los atributos (por ejemplo, un radio negativo o una altura cero), se generará un error semántico. El programa debe garantizar que todas las figuras generadas sean válidas.
    - Ejemplo:
        - Incorrecto: ```C -10 20 30 azul.``` (radio negativo no es válido).

- Inmutabilidad de Atributos:
Una vez procesado un atributo en una figura, no puede ser modificado dentro de esa misma instrucción. Si el usuario intenta modificar un atributo ya procesado, el sistema deberá lanzar un error semántico.
    - Ejemplo:
      - Incorrecto: ```R 10 20 30 40 rojo 50.``` (intento de cambiar ancho después de definirlo).

---

# Semántica
La semántica del lenguaje define el comportamiento de los comandos y la manera en que estos generan elementos gráficos SVG. Cada comando se interpreta y se transforma en una figura SVG válida, respetando las reglas de interpretación que se detallan a continuación.

Comportamiento General:
- Inicio del Programa: El programa comienza leyendo los comandos desde la entrada estándar (stdin), línea por línea.
Cada línea contiene un comando que representa la creación de una figura, junto con sus atributos.
Los comandos válidos son procesados inmediatamente y transformados en su equivalente SVG, que se imprime en la salida estándar (stdout).

- Procesamiento de Comandos: Cada comando sigue un formato específico y es procesado según el tipo de figura que define. Los tipos de figura soportados incluyen:
  - R para rectángulos
  - C para círculos
  - E para elipses
  - L para líneas
  - T para textos
  
  Si el comando no coincide con ninguno de estos tipos, se muestra un mensaje de error indicando que el comando es inválido.

- Interpretación de Atributos: Los atributos de cada figura son interpretados según su tipo. Los atributos incluyen coordenadas (posición), dimensiones (ancho, alto, radio, etc.), color de relleno y grosor de línea (en el caso de las líneas).

  Ejemplo de comportamiento: ```R 10 20 30 40 rojo.``` se interpreta como un rectángulo (```<rect>```) con las coordenadas (10, 20), un ancho de 30, un alto de 40, y color de relleno rojo.
  
  Resultado esperado en SVG:
    ```SVG
    <rect x="10" y="20" width="30" height="40" fill="red" />
    ```

- Conversión de Colores: Los colores ingresados como nombres en español (rojo, verde, azul, etc.) se convierten automáticamente a sus equivalentes en inglés para SVG (red, green, blue, etc.).
Si se ingresa un color no reconocido, se asigna el color negro (black) por defecto.

- Generación de Elementos SVG: Cada comando genera un elemento SVG con los atributos especificados.
    - Ejemplo:
        - Comando: ```C 50 50 20 azul.```
    - Resultado SVG:
        ```SVG
        <circle cx="50" cy="50" r="20" fill="blue" />
        ```

- Comportamiento de Figuras:
    - Rectángulo (r): Se representa como ```<rect>```. Requiere los atributos: x, y (coordenadas), width (ancho), height (alto), y fill (color).
      - Ejemplo: ```R 10 20 30 40 verde.```
      - Resultado:
        ```SVG
        <rect x="10" y="20" width="30" height="40" fill="green" />
        ```
    - Círculo (c): Se representa como ```<circle>```. Requiere los atributos: cx, cy (coordenadas del centro), r (radio), y fill (color).
        - Ejemplo: ```C 50 50 20 azul.```
        - Resultado:
            ```SVG
            <circle cx="50" cy="50" r="20" fill="blue" />
            ```
    - Elipse (e): Se representa como ```<ellipse>```. Requiere los atributos: cx, cy (coordenadas del centro), rx (radio horizontal), ry (radio vertical), y fill (color).
        - Ejemplo: ```E 50 50 30 20 rojo.```
        - Resultado:
            ```SVG
            <ellipse cx="50" cy="50" rx="30" ry="20" fill="red" />
            ```
  - Línea (l): Se representa como ```<line>```. Requiere los atributos: x1, y1 (coordenadas de inicio), x2, y2 (coordenadas de fin), stroke (color del trazo), y stroke-width (grosor de la línea).
    - Ejemplo: ```L 10 10 50 50 negro 2.```
    - Resultado:
        ```SVG
        <line x1="10" y1="10" x2="50" y2="50" stroke="black" stroke-width="2" />
        ```
- Manejo de Errores: Si los atributos de una figura están incompletos o mal formados, se mostrará un mensaje de error indicando que los atributos no son válidos.
    - Ejemplo de error:
      - Comando: ```R 10 20 azul.```
      - Resultado: Los atributos ingresados no son válidos
- Valores por Defecto: Si algún atributo no es proporcionado (como el color), el programa asigna un valor por defecto.
El color por defecto es negro (black) si no se especifica ninguno.
    - Ejemplo:
        - Comando: ```R 10 20 30 40.```
        - Resultado SVG:
            ```SVG
            <rect x="10" y="20" width="30" height="40" fill="black" />
            ```
- Ignorar Caracteres Innecesarios: Los espacios en blanco adicionales entre los tokens o las líneas vacías son ignorados. El programa procesa solamente los tokens válidos.
    - Ejemplo: ```R 10 20 30 40 rojo.``` se procesa correctamente como:
        ```SVG
        <rect x="10" y="20" width="30" height="40" fill="red" />
        ```
- Orden de Ejecución: Los comandos son procesados en el orden en que se ingresan. Cada comando genera un elemento SVG en el mismo orden en que fue recibido.
El programa no guarda un estado global de las figuras generadas anteriormente, por lo que cada comando es independiente.
- Finalización del Programa: El programa continúa leyendo y procesando comandos hasta que se alcanza el final de la entrada estándar (EOF). Una vez que esto ocurre, el programa termina.

---

# Ejemplos de Uso

### 1. Crear un Rectángulo
Para crear un rectángulo, debes ingresar un comando en el formato `R x y ancho alto color .`.

#### Entrada: ```R 10 20 100 50 rojo .```

#### Salida en SVG:
```xml
<rect x="10" y="20" width="100" height="50" fill="red" />
```

### 2. Crear un Círculo
El comando para crear un círculo tiene el formato ```C cx cy radio color .```.

#### Entrada: ```C 50 50 25 azul .```
#### Salida en SVG:
```xml
<circle cx="50" cy="50" r="25" fill="blue" />
```

### 3. Crear una Elipse
Para generar una elipse, el formato del comando es ```E cx cy radioX radioY color .```.

#### Entrada: ```E 75 75 50 25 verde .```
#### Salida en SVG:
```xml
<ellipse cx="75" cy="75" rx="50" ry="25" fill="green" />
```

### 4. Crear una Línea
El formato para crear una línea es ```L x1 y1 x2 y2 color grosor .```.

#### Entrada: ```L 10 10 100 100 negro 2 .```
#### Salida: 
```xml
<line x1="10" y1="10" x2="100" y2="100" stroke="black" stroke-width="2" />
```

### 5. Uso de Valores por Defecto
Si no se especifica un color, el sistema asigna el color negro por defecto.

#### Entrada: ```R 20 30 80 40 .```
#### Salida:
```xml
<rect x="20" y="30" width="80" height="40" fill="black" />
```

### 6. Manejo de Errores
Si el número de parámetros es incorrecto o si los valores no son válidos, se mostrará un mensaje de error.

#### Entrada: ```R 10 20 30 azul .```
#### Salida: "Los atributos ingresados no son válidos"

### 7. Comando con Espacios Adicionales
Los espacios adicionales entre los parámetros no afectan el procesamiento del comando.

#### Entrada: ```R    10   20    100   50    rojo .```

#### Salida:
```xml
<rect x="10" y="20" width="100" height="50" fill="red" />
```


