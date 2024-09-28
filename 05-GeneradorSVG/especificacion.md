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

- **Obligatoriedad**: Los atributos `tipo`, `tamanio`, y `posicion` son obligatorios para la creación de una figura o base. Si los otros atributos no son especificados, se cargarán valores por defecto.
  
- **Copia de Figuras**: Al copiar una figura, se puede modificar solo uno de los parámetros usando `&`, lo que indica que se debe copiar el valor existente en esa posición. Esto permite una rápida modificación sin necesidad de redefinir todos los atributos.
  
- **Bases**: Las bases permiten crear moldes a partir de los cuales se pueden generar múltiples instancias, donde los valores no especificados quedan como variables a completar posteriormente. Este enfoque facilita la creación de varias figuras similares sin redundancia en el código.
  
- **Figuras Relativas**: `*figura` indica que esta figura tendrá una posición relativa a su figura padre. Si no tiene figura padre, no tendrá ningún efecto.

### Restricciones Semánticas

- **Tipos de Datos**: Cada tipo de figura recibe un conjunto específico de parámetros. Por ejemplo, un círculo puede recibir radio (R) o diámetro (D), mientras que un rectángulo requiere ancho y alto. Esto asegura que cada figura tenga los atributos adecuados para su representación.
  
- **Variables a Completar**: El uso de `_` en la definición de bases permite que estos valores sean completados posteriormente, garantizando flexibilidad en la creación de instancias. Esto significa que se pueden definir moldes generales que se adaptan a diferentes contextos.


