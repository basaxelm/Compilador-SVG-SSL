Implementación #X:
    En esta implementación, los estados y transiciones se definen en una tabla. La tabla define para cada estado y entrada cuál es el siguiente estado y la acción a tomar.
    Los estados se representan mediante una enumeración (enum). Esto permite que los estados sean identificadores simbólicos en lugar de simples enteros ([1][0]), lo que mejora la legibilidad del código.
    Las transiciones se representan mediante una tabla de transiciones, que es una matriz bidimensional. Las filas de la matriz corresponden a los estados actuales y las columnas corresponden a los símbolos de entrada. Cada celda de la matriz contiene el estado siguiente y la acción correspondiente para una combinación de estado actual y símbolo de entrada.
