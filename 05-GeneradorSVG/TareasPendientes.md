## Lista de tareas para la Especificación
- ~~Nombre del lenguaje: Definir el nombre de la notación o lenguaje que estamos. Yo propusé "SVGrafica", pero todavía no está decidido.~~    
  (HECHO: SVGrafica)
- ~~Diferenciación semántica y sintáctica: Revisar que las restricciones semánticas no se mezclen con las reglas sintácticas. Cada una debe estar claramente separada.~~
- ~~Etiqueta ```<svg>```: Verificar si es necesario que todos los elementos SVG estén contenidos dentro de una etiqueta principal ```<svg>```. Si es así, modificar los ejemplos para incluir esta etiqueta.~~ (HECHO: Si es necesario o no podría dibujarse sin el lienzo)
- ~~Atributos de las figuras SVG: Decidir si es necesario especificar explícitamente en la semántica los atributos que hemos seleccionado para cada figura y aclarar que no implementamos ni usamos todos los atributos disponibles en SVG. Definir si debemos justificar por qué nuestro lenguaje utiliza solo ciertos atributos o si basta con lo indicado en la BNF para que esto quede claro.~~     
  (HECHO: Simplicidad en vision)
- ~~Ejemplo completo: Crear un ejemplo que abarque todas las capacidades del lenguaje. Este ejemplo debe incluir una nota al pie o un comentario diciendo que se basó en un diseño de tarjeta postal de Smalltalk, con un enlace como referencia. Como ahora tiene palabras clave como "VIEWPORT" hay q hacerlo de nuevo. (https://imgur.com/fVXzzCC.png) ~~
- Distinción entre KEYWORD y COLOR: Analizar si conviene mantener la distinción entre KEYWORD y el token COLOR. El profesor advirtió que podría generar complicaciones más adelante si no hacemos la distinción. (NOTA: Por el momento no puedo ver las complicaciones, ya lo sabremos más adelante, por el momento conservemos KEYWORD y COLOR por separado)
- ~~Clasificación de tokens: En la sección léxica, describir claramente los tipos de tokens, no solo enumerarlos. Añadir una introducción que explique cuales son los tipos de tokens que existen.~~
  (HECHO: Revisar y tachar tarea si convence)
- ~~Pensar si conviene agregar el token "COMENTARIO"~~ (HECHO: Fue agregado, algo me dice que si es necesario por más que no se lo utilicen para dibujar las figuras en SVG.)
- ~~Token LITERAL_TEXTO: Verificar que el token para el contenido de un <text> se llame LITERAL_TEXTO y que su expresión regular sea '[^']*'.~~
  (HECHO: Ver correccion y tachar si esta ok)
- ~~Axioma en BNF: Cambiar el nombre del axioma principal en la BNF de <programa> a <unidad-de-traduccion>, como prefiere el profesor.~~
  (HECHO: Modificar en la parte semantica)
- ~~Atributos de relleno: Revisar si es posible que una figura tenga múltiples atributos de relleno (como rojo y luego azul). Como recomendación del profesor si es que se permite, el último ingresado debe ser el que predomine~~.
  (NOTA: por como definimos la sintaxis no estaria permitido, deberia saltar un error desde el parser supongo, esto lo planteo el profesor por que el grupo que expuso definio en el BNF que podia recibir varios atributos sin verificar si se repetian o no, en nuestro caso no veo necesario agregar esto.)
- Semántica general y específica: Quizas para no repetir texto revisar por cada constructo si es que puede tener una semántica general, seguida por restricciones de comportamiento más específicas. (Nota: No se si para nuestro lenguaje aplique tener eso. Yo considero que los constructos que estan cerca del axioma podrian tener semantica y restricciones generales.)
- ~~Estructura clara de la especificación: La especificación debe estar bien organizada. El título y subtítulos deben dejar en claro de qué trata el documento.~~
- ~~Coordenadas fuera del lienzo: Añadir una restricción semántica que asegure que las coordenadas de las figuras estén dentro del lienzo. Esta regla debe estar en positivo, es decir: "Las coordenadas deben estar dentro de los límites del lienzo."~~ (Hecho)
- ~~Formato positivo de restricciones: Reformular las restricciones semánticas para que estén en positivo. Evitar frases como "Cuando... devolverá un error" y reemplazarlas con declaraciones afirmativas.~~ (Hecho)
- ~~Atributos del lienzo: Decidir si los atributos del lienzo pueden modificarse o si estarán predefinidos (hardcodeados). Esto debe quedar claro en la especificación.~~
  (Nota: agregue la opcion del lienzo en la parte svgrafica, revisar si convence, en principio solo recibiria las dimensiones. Si esta ok tachar esta tarea)
- Revisar la especificación de la semántica, no se me ocurre mucho por agregar ahi. Es que no tiene que tener algo que desde la BNF o desde los REGEX de los tokens se pueda inferir. Hay q tener ojo de aguila. Quizas ustedes ven algo mejor.
- Decidir si una figura puede cruzar los limites del lienzo sin informar errores, yo pensé q no porque no habría nada para anotar en restricciones semanticas y tambien porque alguna ayuda le tenemos que dar al usuario ya que las figuras dependen del lienzo para ser visibles. Y si la figura cruza los limites se informa el error.
- ~~Decidir sobre la palabra clave VIEWPORT, al agregarlo también genera la duda de si es posible definir nuevamente un lienzo en la misma instancia del programa. Yo en la semantica pusé q no, decidir en grupo.~~
  - Ejemplo: 
    ```
    VIEWPORT 200 200 .
    r 10 20 30 40 "rojo" .
    VIEWPORT 400 400 .
    r 0 0 300 340 "rojo" .
    ```
---

### Feedback del profe 15/10/24

-  Visión: No esta mal, no hay que quitar nada. Lo que se podría agregar es un tl;dr
Que es eso? Basicamente un mini resumen al principio que sintetice la visión.

- Repasar las restricciones semánticas: muchas de ellas ya están especificadas a nivel sintáctico por lo que se las podría eliminar.

- Repasar la sintaxis de ```<color>```: en todas las figuras, por bnf ```<color>``` es un atributo que es obligatorio, pero que semánticamente aclaramos que es opcional. Simplemente hay que resolver la sintaxis en bnf para permitir que sea opcional


## Lista de tareas para la Implementación
- Estructura modular: Dividir la implementación en módulos bien definidos, donde cada archivo fuente tenga una única responsabilidad. Las interfaces entre estos módulos deben estar claramente especificadas.
- ~~Gráfico de dependencias (Crédito extra): Crear un gráfico que muestre las dependencias entre los módulos, indicando quién depende de quién y quién conoce a quién.~~ (HECHO, no quiere decir que sea el definitivo)
- Tokens fuera del Scanner: Los tokens solo deben ser utilizados por el Scanner. El resto del sistema debe trabajar con una representación interna más abstracta, no con los tokens en sí.
- Verificador semántico: Crear un verificador semántico que incluya dos archivos de cabecera (headers), uno para los tipos de tokens y otro para las figuras. Este verificador debe tener muchos checks.
- Generador de código: Implementar un módulo GeneradorDeCodigo que pueda detectar cuando falta un parámetro opcional y asignarle un valor por defecto. Esta tarea es responsabilidad del Parser.
- Función Match(): La función Match() del Scanner debe poder identificar los tipos de tokens. 
- Variable global en el Parser: Usar una variable global en el Parser que represente el token actual, para facilitar el análisis sintáctico.
- Función EmitirSVGParaCoordenadas(): Implementar la función EmitirSVGParaCoordenadas(unNumero, otroNumero) de la siguiente manera:
  - En línea (recomendado): Ir emitiendo código SVG directamente al stdout usando printf, generando las coordenadas en tiempo real.
  - Fuera de línea (opcional): Crear una estructura de datos en memoria que represente las figuras geométricas, luego recorrer esta estructura para generar el código SVG.
- Función GetNextToken(): Implementar la función GetNextToken() como una máquina de estados (no con strCompare). En realidad al profesor no le importa mucho como lo implementemos, usar strCompare dijó que era válido. Aunque usar máquinas de estado demostraría que aplicamos conceptos que vimos clases anteriores.
- Tablas para GetNextToken(): Considerar el uso de tablas que contengan todos los posibles identificadores (colores, atributos, etc.), y usar bsearch para hacer coincidir los identificadores con los tokens definidos.