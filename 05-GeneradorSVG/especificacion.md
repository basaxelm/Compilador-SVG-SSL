# Especificación del Lenguaje SVG

## Visión General
Este lenguaje está diseñado para facilitar la creación y manipulación de gráficos SVG de forma intuitiva. Se basa en un paradigma declarativo, permitiendo a los usuarios definir figuras y sus atributos de manera estructurada. La sintaxis es clara y accesible, lo que permite una rápida comprensión y compilación, aunque requiere un conocimiento básico de la organización del código, a su vez se promueve la reutilización de elementos a través de "bases" y "copias".

- La estructura del lenguaje permite una compilación eficiente. Sin embargo, requiere que los usuarios comprendan bien cómo se deben organizar los atributos para evitar errores.
- La sintaxis está diseñada para ser lo más intuitiva posible, permitiendo que incluso los usuarios con un conocimiento limitado puedan crear figuras rápidamente.
- Al incorporar conceptos de bases y agrupaciones, el lenguaje busca fomentar la creación de gráficos complejos de manera organizada y limpia.
  
## Léxica

### Palabras Clave
- `figura`, `base`, `tipo`, `tamanio`, `posicion`, `relleno`, `borde`, `contenido`, `agrupar`

### Identificadores
- Nombres de figuras y bases (ej. `figura1`, `base1`, `Grupo1`), deben comenzar con una letra minuscula y pueden contener letras, números y guiones bajos.

### Delimitadores
- `{}` para definir el cuerpo de una figura o base.
- `;` para finalizar una declaración.
- `,` para separar atributos dentro de una declaración.
- `()` para encapsular parametros de los atributos

### Comentarios
- Los comentarios se inician con `#` y se extienden hasta el final de la línea.
- Para comentarios de multiples lineas se indican con `##` tanto al incio como al final.

### Marcador
- `_` indica un valor que debe ser completado posteriormente.

### Expresiones Regulares
```
IDENTIFICADOR   ::= [a-z][a-zA-Z0-9_]*

TIPO            ::= tipo\((circulo | cuadrado | elipse | linea | texto)\)

TAMANIO         ::= tamanio\((\d+|\d+,\s*\d+|r\d+|d\d+|rx\d+|ry\d+|dx\d+|dy\d+)\)

POSICION        ::= posicion\((\d+,\s*\d+)\)

RELLENO         ::= relleno\((color)\)

BORDE           ::= borde\((color,\s*\d+,\s*trazo\(\w+\))\)

CONTENIDO       ::= contenido\((*figura(,\s*\*figura)*)\) # Permite incluir múltiples figuras

FIGURA          ::= figura IDENTIFICADOR\{ ... \}

BASE            ::= base IDENTIFICADOR\{ ... \}

COMENTARIO      ::= ##.*

COPIA           ::= &  # Indica que se debe copiar el valor existente

MARCADOR        ::= _   # Indica un valor a completar

*FIGURA         ::= *figura # Indica que la figura tendrá una posición relativa a su figura padre 
```

## Sintactica

La sintaxis del lenguaje se describe utilizando una notación BNF (Backus-Naur Form). A continuación se presentan las definiciones relevantes:
```
<programa>      ::= <figura> | <base> | <grupo>*

<figura>        ::= <IDENTIFICADOR> { <atributos> }

<base>         ::= base <IDENTIFICADOR> { <atributos> }

<atributos>    ::= <tipo> ; <tamanio> ; <posicion> ; <relleno> ; <borde> ; <contenido>*

<tipo>         ::= tipo(<TIPO>)

<tamanio>      ::= tamanio(<VALOR>)

<posicion>     ::= posicion(<VALOR>)

<relleno>      ::= relleno(<COLOR>)

<borde>        ::= borde(<COLOR>, <VALOR>, <TRAZO>)

<grupo>        ::= <IDENTIFICADOR> = agrupar[<figura>*]

<obligatorios>  ::= <tipo> ; <tamanio> ; <posicion>  # Obligatorios

<opcional>     ::= <relleno> | <borde> | <contenido>*  # Opcionales

<variable>     ::= _  # Marcador a completar

<figura_relativa> ::= * <IDENTIFICADOR> { ... }  # Figura con posición relativa
```

## Semántica

El lenguaje permite la definición de figuras geométricas a través de estructuras que especifican su tipo, tamaño, posición, relleno y borde. A continuación, se detallan las reglas semánticas y restricciones del lenguaje.

### Reglas Semánticas

- **Obligatoriedad**: Una figura debe contener obligatoriamente los atributos tipo, tamanio, y posicion. Si alguno de estos atributos está ausente, se generará un error semántico. Atributos opcionales como `relleno` y `borde` permiten personalizar el estilo de la figura. Si no se especifican, se utilizarán valores predeterminados.

- **Reutilización de Figuras**: El lenguaje permite la reutilización de figuras y atributos para facilitar la creación de gráficos repetitivos o similares. Al usar el operador `&`, una figura puede copiar todos los atributos de una figura previamente definida, permitiendo modificaciones en atributos específicos sin necesidad de redefinir la figura entera. La semántica de este operador indica que solo los valores modificados serán sobreescritos, mientras que los demás se mantienen igual.
  - Ejemplo: Si la figura figura1 tiene definidos un tamanio y un posicion, figura2 &figura1 copiará esos atributos, y el usuario podrá modificar solo los atributos deseados.
  
- **Bases**: Las bases permiten crear moldes a partir de los cuales se pueden generar múltiples instancias, donde los valores no especificados quedan como variables a completar posteriormente. Este enfoque facilita la creación de varias figuras similares sin redundancia en el código.
- **Valores por Defecto**: Cuando ciertos atributos opcionales no se especifican (como el relleno o borde), el sistema aplicará valores por defecto. Estos valores son definidos en la implementación del lenguaje, y permiten que las figuras se dibujen correctamente incluso sin todas las especificaciones detalladas.
  - Valores por Defecto Predeterminados:
    - relleno: Si no se especifica, el relleno puede ser transparente o de un color por defecto (como blanco).
    - borde: Si no se define, puede no haber borde o aplicarse un borde por defecto de color negro y grosor mínimo.
- **Figuras Relativas**: `*figura` indica que esta figura tendrá una posición relativa a su figura padre. Si no tiene figura padre, no tendrá ningún efecto.
- **Secuencia de Ejecución**: Las figuras se dibujan en el orden en que son definidas en el programa. Si una figura es definida antes que otra,   significa que figuras dibujadas más tarde se colocarán por debajo de las figuras anteriores si ocupan la misma área del lienzo.
- **Tipo de Figura**: Cada figura tiene un conjunto de parámetros esperados según su tipo.
    - Un circulo debe recibir un valor de radio o diámetro.
    - Un rectangulo debe tener definidos ancho y alto.
    - Las lineas requieren las posiciones de inicio y fin.
  
### Restricciones Semánticas

- **Tipos de Datos**: Cada tipo de figura recibe un conjunto específico de parámetros. Por ejemplo, un círculo puede recibir radio (R) o diámetro (D), mientras que un rectángulo requiere ancho y alto. Esto asegura que cada figura tenga los atributos adecuados para su representación.
  
- **Variables a Completar**: El uso de `_` en la definición de bases permite que estos valores sean completados posteriormente, garantizando flexibilidad en la creación de instancias. Esto significa que se pueden definir moldes generales que se adaptan a diferentes contextos.

- **Atributos Obligatorios**: No se puede crear una figura sin los atributos obligatorios: tipo, tamanio y posicion. Si alguno de estos atributos falta, se generará un error y la figura no se dibujará.
- **Duplicidad de Atributos**: No se pueden definir atributos obligatorios más de una vez para la misma figura. Si un atributo, como tamanio, se especifica varias veces, el sistema tomará únicamente el último valor definido y ignorará los anteriores
- **Valores Incompatibles**: No se puede utilizar un tamanio incompatible con el tipo de figura. Por ejemplo, un circulo debe recibir un radio o diámetro, mientras que un rectangulo necesita ancho y alto. Si se proporcionan valores inadecuados, se generará un error semántico.
- **Figuras Relativas**: Una figura no puede ser relativa (*figura) si no tiene una figura padre definida. Esto resultará en un error, ya que no puede calcular su posición sin un contexto de referencia.
- **Copia de Figuras**: No se puede usar el operador & para copiar atributos de una figura que no ha sido definida previamente. Esto causará un error de referencia, impidiendo la ejecución del programa.
- **Valores por Defecto**: Si se utilizan valores por defecto para relleno o borde, estos no pueden ser modificados una vez la figura ha sido dibujada. Cambiar estos atributos después de la creación de la figura generará un error, ya que no se puede modificar el estado de la figura una vez que se ha completado su dibujo.
- **Espacios y Delimitadores**: Se permite un número indefinido de espacios entre atributos, pero no se pueden utilizar delimitadores inválidos. Por ejemplo, usar caracteres no permitidos (como símbolos extraños) como parte de los identificadores o atributos resultará en un error de sintaxis.