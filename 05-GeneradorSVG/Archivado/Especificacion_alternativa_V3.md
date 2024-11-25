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
<rect x="10" y="20" width="100" height="50" fill="red" />
```

### Ejemplo que demuestre todas las características del lenguaje:
![SVGrafica](https://imgur.com/fVXzzCC.png)

## Especificación del nivel Léxico mediante Regex:
El léxico del lenguaje define los tokens que se aceptarán en las entradas. Los tokens principales corresponden a figuras geométricas, coordenadas, tamaños y colores. A continuación se presentan los tokens utilizando expresiones regulares:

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
    \d+
    ```
3. CADENA_LITERAL:
El contenido del texto debera insertarse entre comillas ("").

    Regex para una cadena de caracteres:
    ```regex
    \".*\"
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
Las palabras clave son términos especiales en nuestro lenguaje, como 'SET', que define figuras completas o moldes con atributos opcionales (marcados con '_'), permitiendo su reutilización y completado posterior.

    Regex para palabras clave:
    ```regex
    (SET)
    ```
7. OPERADOR
Los operadores en nuestro lenguaje incluyen '=' para asignar figuras a identificadores, '@' para referenciar figuras existentes, y '::' para completar figuras parcialmente definidas.

    Regex para operadores:
    ```regex
    (= | @ | ::)
    ```

---

## Especificación del nivel Sintáctico mediante BNF
```C
<programa> ::= <figura> "."| <definicion_figura> "."| <referencia> "."| <completado> "."
<definicion_figura> ::= "SET" <identificador> "=" <figura_molde> 
<identificador> ::= <letra> | <identificador> <letra> | <identificador> <dígito>
<letra> ::= "a" | "b" | "c" | ... | "z" | "_"
<dígito> ::= "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9"
<referencia> ::= "@" <identificador>
<completado> ::= "@" <identificador> "::" <atributo_faltante>+

<figura> ::= <rectangulo> | <circulo> | <elipse> | <linea> | <texto> 
<rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> <color> 
<circulo> ::= "C" <coordenada> <coordenada> <radio> <color> 
<elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> <color> 
<linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> <grosor> <color> 
<texto> ::= "T" <coordenada> <coordenada> <tamaño> <color> <contenido> 
<figura_molde> ::= <rectangulo_molde> | <circulo_molde> | <elipse_molde> | <linea_molde> | <texto_molde>
<rectangulo_molde> ::= "R" <coordenada_o_faltante> <coordenada_o_faltante> <ancho_o_faltante> <alto_o_faltante> <color_o_faltante> 
<circulo_molde> ::= "C" <coordenada_o_faltante> <coordenada_o_faltante> <radio_o_faltante> <color_o_faltante> 
<elipse_molde> ::= "E" <coordenada_o_faltante> <coordenada_o_faltante> <radiox_o_faltante> <radioy_o_faltante> <color_o_faltante> 
<linea_molde> ::= "L" <coordenada_o_faltante> <coordenada_o_faltante> <coordenada_o_faltante> <coordenada_o_faltante> <grosor_o_faltante> <color_o_faltante> 
<texto_molde> ::= "T" <coordenada_o_faltante> <coordenada_o_faltante> <tamaño_o_faltante> <color_o_faltante> <contenido_o_faltante> 
<atributo_faltante> ::= <coordenada>|<ancho>|<alto>|<radio>|<radioX>|<radioY>|<grosor>|<fuente>|<color>|<contenido>
<coordenada_o_faltante> ::= "_" | <coordenada>
<ancho_o_faltante> ::= "_" | <ancho>
<alto_o_faltante> ::= "_" | <alto>
<radio_o_faltante> ::= "_" | <radio>
<radioX_o_faltante> ::= "_" | <radiox>
<radioY_o_faltante> ::= "_" | <radioy>
<grosor_o_faltante> ::= "_" | <grosor>
<tamaño_o_faltante> ::= "_" | <tamaño>
<color_o_faltante> ::= "_" | <color>
<contenido_o_faltante> ::= "_" | <contenido>
<coordenada> ::= <digito>
<ancho> ::= <digito>
<alto> ::= <digito>
<radio> ::= <digito>
<radioX> ::= <digito>
<radioY> ::= <digito>
<grosor> ::= <digito>
<tamaño> ::= <digito> | ε
<color> ::= "rojo" | "verde" | "azul" | "amarillo" | "negro" | "blanco" | ε
<contenido> ::= <simbolo> | <contenido> <simbolo>
<simbolo> ::= "a" | "b" | "c" | ... | "z" | "A" | "B" | "C" | ... | "Z" |  "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9" | "_" | ...


```

---

## Especificación del nivel semántico mediante LN:

1. Constructo Programa
   
   Constructo sintactico:
   ```
    <programa> ::= <figura> "."| <definicion_figura> "."| <referencia> "."| <completado> "."
   ```
   Especificación del comportamiento:
    - El constructo actúa como el punto de entrada del intérprete o compilador. Se puede elegir entre tres posibles estructuras (una figura, una definición de figura, o una referencia y completado de una figura) y se ejecuta la lógica asociada a esa opción.
  
    Restricciones Semánticas:
    - Un programa debe consistir en una figura válida, una definición de figura, una referencia o completado.
    - Todas las estructuras deben finalizar con el operador "." .
    - Si no se cumple ninguna de esas tres opciones, el programa no es semánticamente válido.

2. Estructura Figura
   
   Constructo sintactico:
   ```
   <figura> ::= <rectangulo> | <circulo> | <elipse> | <linea> | <texto>
   ```
   Especificación del comportamiento:
   - Según la figura específica seleccionada, el comportamiento será dibujar la figura correspondiente con los atributos proporcionados
    
   Restricciones Semánticas:
   - La figura debe ser una de las formas válidas: un rectángulo, círculo, elipse, línea o texto.
   - Cada figura tiene atributos obligatorios que deben estar bien definidos (como coordenadas, tamaños)
   - Cada figura tiene un conjunto de atributos específicos en un orden determinado. Estos atributos no son intercambiables entre figuras, por lo que cada tipo de figura debe respetar el formato de atributos que le corresponde
  
3. Estructura Rectangulo
   
   Constructo sintactico:
    ```
    <rectangulo> ::= "R" <coordenada> <coordenada> <ancho> <alto> <color> 
    ```
    Especificación del Comportamiento:
    - Se dibuja un rectángulo de acuerdo con las coordenadas de inicio, con el ancho, alto y color especificados.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - No es posible cambiar el orden de los atributos.
    - El valor de los atributos coordenada, ancho y alto debe ser un número entero positivo.
    - Es importante que esten completos todos los atributos: no está permitido el uso del operador "_".
    - No es posible seguir agregando más atributos, si es que ya han sido completados previamente, en cuyo caso arrojará un mensaje de error.
    - El color debe ser uno de los colores válidos: rojo, verde, azul, amarillo, negro o blanco
    - De ingresarse otro color que no es válido, se informará que el color ingresado no es correcto.

4. Estructura Circulo
   
   Constructo sintactico:
   ```
    <circulo> ::= "C" <coordenada> <coordenada> <radio> <color> 
   ```
    Especificación del comportamiento:
    - Dibuja un círculo con las coordenadas dadas como centro del círculo, el radio especificado, y el color elegido.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - No es posible cambiar el orden de los atributos.
    - Es importante que esten completos todos los atributos: no está permitido el uso del operador "_".
    - El valor de los atributos coordenada y radio debe ser un número entero positivo.
    - El color debe ser uno de los colores válidos: rojo, verde, azul, amarillo, negro o blanco
    - No es posible seguir agregando más atributos, si es que ya han sido completados previamente, en cuyo caso arrojará un mensaje de error. 

5. Estructura Elipse
   
   Constructo sintactico:
   ```
    <elipse> ::= "E" <coordenada> <coordenada> <radioX> <radioY> <color> 
   ```
    Especificación del comportamiento:
    - Dibuja una elipse con los radios especificados (radioX y radioY) a partir de un centro dado por las coordenadas.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - No es posible cambiar el orden de los atributos.
    - Es importante que esten completos todos los atributos: no está permitido el uso del operador "_".
    - El valor de los atributos coordenada, radioX y radioY debe ser un número entero positivo.
    - El color debe ser uno de los colores válidos: rojo, verde, azul, amarillo, negro o blanco
    - No es posible seguir agregando más atributos, si es que ya han sido completados previamente, en cuyo caso arrojará un mensaje de error. 

6. Estructura Linea
   
   Constructo sintactico:
   ```
    <linea> ::= "L" <coordenada> <coordenada> <coordenada> <coordenada> <grosor> <color> 
   ```
   Especificación del comportamiento:
    - Dibuja una línea desde el primer par de coordenadas como inicio hasta el segundo par como final de la linea, con el grosor y color especificados.
    - Es posible que el usuario quiera dibujar una linea invisible, ingresando el grosor en 0.
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

   Restricciones Semánticas:
    - No es posible cambiar el orden de los atributos.
    - Es importante que esten completos todos los atributos: no está permitido el uso del operador "_".
    - El valor de los atributos coordenada y grosor debe ser un número entero positivo.
    - El color debe ser uno de los colores válidos: rojo, verde, azul, amarillo, negro o blanco
    - No es posible seguir agregando más atributos, si es que ya han sido completados previamente, en cuyo caso arrojará un mensaje de error. 

7. Estructura Texto
   
   Constructo sintactico:
   ```
    <texto> ::= "T" <coordenada> <coordenada> <tamaño> <color> <contenido> 
   ```
    Especificación del comportamiento:
    - Dibuja un texto en la posición especificada según las coordenadas, un tamaño de letra, un color dado, y con el contenido proporcionado.
    - En caso de no especificarse un tamaño, se aplicará el tamaño por defecto "20".
    - En caso de no especificarse un color, se aplicará el color por defecto "negro".

    Restricciones Semánticas:
    - No es posible cambiar el orden de los atributos.
    - Es importante que esten completos todos los atributos: no está permitido el uso del operador "_".
    - El valor de los atributos coordenada y tamaño debe ser un número entero positivo.
    - El color debe ser uno de los colores válidos: rojo, verde, azul, amarillo, negro o blanco
    - El contenido del texto debe estar entre comillas doble ("") y puede incluir letras, dígitos y algunos signos de puntuación.

8. Estructura Definición Figura
   
   Constructo sintactico:
   ```
    <definicion_figura> ::= "SET" <identificador> "=" <figura> | "SET" <identificador> "=" <figura_molde>
   ```
   Especificación del comportamiento:
   - Esta regla permite definir una figura o un molde de figura bajo un nombre específico, lo que permite reutilizar ese nombre más adelante en el programa.
   - No se dibujará la figura porque es la definición de la misma

   Restricciones Semánticas:
   - El identificador que se utiliza con SET debe ser único en el contexto del programa, para evitar redefiniciones conflictivas.
   - La figura o figura molde debe estar correctamente definida según las reglas sintácticas del lenguaje.

9. Estructura Figura Molde
    
   Constructo sintactico:
   ```
    <figura_molde> ::= <rectangulo_molde> | <circulo_molde> | <elipse_molde> | <linea_molde> | <texto_molde>
   ```
   Especificación del comportamiento:
    - Esta regla permite definir una de las figuras válidas bajo un nombre especifico.
    - La figura a definir no será dibujada en principio hasta tanto sea inicializada a través de su referencia. 

   Restricciones Semánticas:
    - Este constructo solo puede ser usado en el contexto de la definición de una figura.

10. Estructura Rectangulo Molde
    
    Constructo sintactico:
    ```
     <rectangulo_molde> ::= "R" <coordenada_o_faltante> <coordenada_o_faltante> <ancho_o_faltante> <alto_o_faltante> <color_o_faltante> 
    ```  
    Especificación del comportamiento:
    - Se permite definir así un rectángulo con las mismas caracteristicas previamente definidas para esta figura. 
    - Es opcional inicializar un atributo con un valor: para ello se puede usar el operador "_" indicando así que será completado cuando sea referenciado posteriormente.

    Restricciones Semánticas:
    - El valor de cada uno de los atributos debe corresponder según lo especificado para un rectángulo.
    - No es posible cambiar el orden de los atributos.
    - Todos los atributos de la figura deben ser especificados, ya sea con un valor o con el operador "_".

11. Estructura Circulo Molde
   
    Constructo sintactico: 
    ```
     <circulo_molde> ::= "C" <coordenada_o_faltante> <coordenada_o_faltante> <radio_o_faltante> <color_o_faltante> 
    ```
    Especificación del comportamiento:
    - Se permite definir así un círculo con las mismas caracteristicas previamente definidas para esta figura. 
    - Es opcional inicializar un atributo con un valor: para ello se puede usar el operador "_" indicando así que será completado cuando sea referenciado posteriormente.

    Restricciones Semánticas:
    - El valor de cada uno de los atributos debe corresponder según lo especificado para un círculo.
    - No es posible cambiar el orden de los atributos.
    - Todos los atributos de la figura deben ser especificados, ya sea con un valor o con el operador "_".

12. Estructura Elipse Molde
   
    Constructo sintactico:
    ```
     <elipse_molde> ::= "E" <coordenada_o_faltante> <coordenada_o_faltante> <radiox_o_faltante> <radioy_o_faltante> <color_o_faltante> 
    ```
    Especificación del comportamiento:
    - Se permite definir así un elipse con las mismas caracteristicas previamente definidas para esta figura. 
    - Es opcional inicializar un atributo con un valor: para ello se puede usar el operador "_" indicando así que será completado cuando sea referenciado posteriormente.

    Restricciones Semánticas:
    - El valor de cada uno de los atributos debe corresponder según lo especificado para un elipse.
    - No es posible cambiar el orden de los atributos.
    - Todos los atributos de la figura deben ser especificados, ya sea con un valor o con el operador "_".

13. Estructura Linea Molde
   
    Constructo sintactico:
    ```
     <linea_molde> ::= "L" <coordenada_o_faltante> <coordenada_o_faltante> <coordenada_o_faltante> <coordenada_o_faltante> <grosor_o_faltante> <color_o_faltante> 
    ```
    Especificación del comportamiento:
    - Se permite definir así una linea con las mismas caracteristicas previamente definidas para esta figura. 
    - Es opcional inicializar un atributo con un valor: para ello se puede usar el operador "_" indicando así que será completado cuando sea referenciado posteriormente.

    Restricciones Semánticas:
    - El valor de cada uno de los atributos debe corresponder según lo especificado para una linea.
    - No es posible cambiar el orden de los atributos.
    - Todos los atributos de la figura deben ser especificados, ya sea con un valor o con el operador "_".

14. Estructura Texto Molde
   
    Constructo sintactico:
    ```
     <texto_molde> ::= "T" <coordenada_o_faltante> <coordenada_o_faltante> <tamaño_o_faltante> <color_o_faltante> <contenido_o_faltante> 
    ```
    Especificación del comportamiento:
    - Se permite definir así un texto con las mismas caracteristicas previamente definidas para esta figura. 
    - Es opcional inicializar un atributo con un valor: para ello se puede usar el operador "_" indicando así que será completado cuando sea referenciado posteriormente.

    Restricciones Semánticas:
    - El valor de cada uno de los atributos debe corresponder según lo especificado para un texto.
    - No es posible cambiar el orden de los atributos.
    - Todos los atributos de la figura deben ser especificados, ya sea con un valor o con el operador "_".

15. Estructura Completado
   
   Constructo sintactico:
   ```
    <completado> ::= "@" <identificador> "::" <atributo_faltante>+
   ```
   Especificación del comportamiento:
   - Permite usar y completar figuras previamente definidas mediante SET. Si una figura tenía partes faltantes, aquí se le completan los valores necesarios.
   - Todo molde o definición de figura no será dibujado, será dibujado al completar sus atributos cuando es reutilizado. O simplemente reutilizado si ya tenía los atributos completos.

   Restricciones Semánticas:
   - El identificador referenciado debe haber sido previamente definido con SET
   - Los atributos faltantes que se completen deben estar dentro de los tipos válidos de atributos (coordenadas, colores, radios, etc.). Y deben ingresarse en orden de acuerdo al orden de atributos que se omitieron en la definición de la figura reutilizable.
   - El lenguaje no permite la sobreescritura de atributos en figuras ya definidas completamente. Si se intenta utilizar el operador '::' para modificar los atributos de una figura existente, esta acción no será posible, ya que el lenguaje no incluye un operador de sobreescritura. Una vez que se han especificado todos los atributos de una figura, estos no pueden ser alterados mediante operaciones adicionales.
   - Si el usuario define un identificador que comience con mayuscula se informara un error.

16. Estructura Referencia
    
    Constructo sintactico:
   ```
    <referencia> ::= "@" <identificador>
   ```
   Especificación del comportamiento:
   - Permite referenciar figuras previamente definidas mediante SET. Este constructo se utiliza para crear una referencia a una figura específica que ha sido creada antes con el constructo "completado" y la totalidad de atributos cargados.

   Restricciones Semánticas:
   - El identificador referenciado debe haber sido previamente definido con SET
   - Este constructo solo es valido para el caso en el que la estructura molde correspondiente no presente atributos faltantes.
   - El lenguaje no permite la sobreescritura de atributos en figuras ya definidas completamente. Si se intenta utilizar el operador '::' para modificar los atributos de una figura existente, esta acción no será posible, ya que el lenguaje no incluye un operador de sobreescritura. Una vez que se han especificado todos los atributos de una figura, estos no pueden ser alterados mediante operaciones adicionales.
   - Si el usuario define un identificador que comience con mayuscula se informara un error.

---

## Más ejemplos de uso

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

### 5. Crear un texto
El formato para crear un texto es ```T x y tamaño color contenido .```.

#### Entrada: ```T 50 50 30 verde "hola mundo" .```
#### Salida: 
```xml
<text x="50" y="50" font-size="30" color="green" > 
hola mundo 
</text>
```

### 5. Uso de Valores por Defecto

#### 5.1 Color por defecto
  Si no se especifica un color, el sistema asigna el color negro por defecto.

  #### Entrada: ```R 20 30 80 40 .```
  #### Salida:
  ```xml
  <rect x="20" y="30" width="80" height="40" fill="black" />
  ```

#### 5.2 Tamaño por defecto
  Al utilizar texto, si no se especifica un tamaño, el sistema asigna el tamaño 20 por defecto.

  #### Entrada: ```T 50 50 verde "hola mundo" .```
  #### Salida:
  ```xml
  <text x="50" y="50" font-size="20" color="green" > 
  hola mundo 
  </text>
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
<rect x="10" y="20" width="100" height="50" fill="red" />
```

### 8. Definición de una figura con atributos incompletos y su completado
Se utilizará la palabra reservada "SET" y los operadores de referencia y completado.

#### Entrada: 
```
SET figura1 = R 10 20 30 _ "rojo" .
@figura1 :: 40 .
```

#### Salida:
```xml
<rect x="10" y="20" width="30" height="40" fill="red" />
```

### 9. Definición de una figura con atributos completos y su reutilización
Se utilizará la palabra reservada "SET" y el operador de referencia.

#### Entrada: 
```
SET figura1 = R 10 20 30 40 "rojo" .
@figura1 .
```

#### Salida:
```xml
<rect x="10" y="20" width="30" height="40" fill="red" />
```

### 10. Definición de una figura con atributos incompletos y su reutilización sin completar los atributos faltantes
Se utilizará la palabra reservada "SET" y el operador de referencia.

#### Entrada: 
```
SET figura1 = R 10 20 30 _ "rojo" .
@figura1 .
```

#### Salida: "No es posible dibujar la figura dado que no tiene los atributos completos"

### 11. Definición de una figura con atributos incompletos y su completado con un orden erroneo
Se utilizará la palabra reservada "SET" y el operador de referencia y completado.

#### Entrada: 
```
SET figura1 = R 10 20 30 _ _ .
@figura1 :: "rojo" 40 .
```

#### Salida: "No es posible dibujar la figura dado que se completo la figura con un orden no válido"

### 12. Definición de una figura con atributos completos y un intento no válido de sobreescritura
Se utilizará la palabra reservada "SET" y el operador de referencia y completado.

#### Entrada: 
```
SET figura1 = R 10 20 30 40 "rojo" .
@figura1 :: R 10 20 30 40 "verde" .
```

#### Salida: "No es posible dibujar la figura dado que no existe el concepto de sobreescritura en nuestro lenguaje (por el momento)"
