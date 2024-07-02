Implementación #X:
    En esta implementación, los estados y transiciones se definen en una tabla. La tabla define para cada estado y entrada cuál es el siguiente estado y la acción a tomar.
    Los estados se representan mediante una enumeración (enum). Esto permite que los estados sean identificadores simbólicos en lugar de simples enteros ([1][0]), lo que mejora la legibilidad del código.
    Las transiciones se representan mediante una tabla de transiciones, que es una matriz bidimensional. Las filas de la matriz corresponden a los estados actuales y las columnas corresponden a los símbolos de entrada. Cada celda de la matriz contiene el estado siguiente y la acción correspondiente para una combinación de estado actual y símbolo de entrada.


* Punto 1b   
  Arbol de expresión para la sentencia nl = nw = nc = 0: 

          =
        /   \
       nl    =
           /   \
          nw    =
              /   \
             nc    0


* Punto 1c   
  Arbol de expresión para la expresión c == ' ' || c == '\n' || c == '\t': 

                      ||
                    /    \
                   /      \
                  /        \
                 ||        ==
               /   \     /    \
              /     \   c    '\t'
             /       \
           ==         ==
         /    \     /    \
        c    ' '   c    '\n'
  
  
* Punto 2b  
  Formalmente, la Maquina de Estado que resuelve este problema es:  
  Una 4-upla (Q, Σ, q0, T) 
  donde:
  * **Q = {IN, OUT}** es un conjunto de estados,
  * **Σ = {tab, sl, esp, otro}** siendo tab='\t', sl='\n', esp=' ', otro=ASCII-{tab, sl, esp},
  * **q0 = OUT** el estado inicial,
  * **T = Q x Σ -> Q x acciones** la funcion de transiciones
  
  Siendo la tabla de transiciones correspondiente:
  |           |    tab     |         sl         |      esp       |      otro       | 
  |-----------|------------|--------------------|----------------|-----------------|
  | **OUT**       | OUT / ε | OUT / ε   | OUT / ε     | IN / longitud = 1         
  | **IN**        | OUT / ++palabras[longitud], longitud = 0 | OUT / ++palabras[longitud], longitud = 0   | OUT / ++palabras[longitud], longitud = 0     | IN / ++longitud   


* Punto 3b
  **GOTO** si se puede usar hoy en día. Además, se encuentra presente en varios lenguajes de programación modernos, aunque en la práctica no se usa, ya que puede ser problemático y difícil de usar. 
  Pero si puede ser útil para salir de dentro de estructuras altamente anidadas. Por ejemplo, dentro de varios ciclos en simultáneo, uno no puede salir de todos en simultáneo con break, por lo tanto un **GOTO** puede ser útil en esta ocasión. Por ejemplo, si hay un error dentro de un **for** fuertemente anidado. (El Lenguaje de Programación C, 2da Edición, de B. Kernighan y D. Ritchie)


