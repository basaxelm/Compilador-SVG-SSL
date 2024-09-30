figura figura1{
    tipo(rectangulo);       ##circulo, cuadrado, elipse, linea , texto (estos definen los datos que reciben los atributos), el tipo indica la cant de parametros que recibira tamanio
    tamanio(5, 5);          ##alto y ancho,cuadrado solo recibiria un lado, circulo podria recibir r5(radio) o d10(diametro), elipses rx10 ry 15 o dx20 dy30 (si fuese texto el contenido va en atributos y se) 
    posicion(10, 10);       ##si fuese un circulo y elipses toman el centro por defecto, cuadrados rectangulos y texto esq sup izq
    relleno(color);             ##al no completar estos campos se usarian los valores por defecto, puediendose modificar en el momento que se desee
    borde(color,grosor(valor), trazo(algo));         ##en textos se imprimiria un texto por defecto"xxxxxxxxxxxxx"
    contenido(*figura7,*figura8,...);                                                                                                                                         
    }

base base1{               ##esta base permitiria crear un molde inicial permitiendo crear varias figuras a partir de esta, dejando sin definir valores cuyos campos deberan completarse. 
    tipo(circulo);               ##esta no representa, no forma ni crea ninguna figura
    tamanio(R5);
    posicion(_, _);
    relleno(_); 
    borde(color(_),grosor(1));
}

figura figura2 = figura1{posicion(20,&);}              ##al copiar se puede modificar datos, cuando tengo que copiar pocas veces o de imprevisto(el & indica que no me importa lo q haya ahi, que tome el valor que estaba)
                                        ##si quisiera copiar a partir del relleno y modificar el rectangulo por un circulo, tambnien deberia modificar el tamanio(recibe menos parametros), seria util y rapido


 ##el uso de bases puede servir para crear fiuguras geometricas iguales por cantidad, si yo se de antemano que parametros pueden variar

base1 figura3{posicion(40,23); relleno(azul);borde(color(azul),&)}               ##la idea de base es para crear elementos de forma masiva, donde se los datos que varian y solo puedo completar no modificar
base1 figura4{posicion(140,123);relleno(rojo);borde(color(verde),&)}

Grupo1 = agrupar[figura3,figura4]          ##puede servir para animaciones en simultaneo si es que se quiere agregar o modificar atributos comunes ()
Grupo1 {relleno(verde)}          ##por ejemplo quiero crear varias figuras de distinta forma pero quiero que el relleno sea del mismo color si a futuro quiero cambiar el color de todos estos, seria util
                                    ##puede ser que sea mejor usar bases en esos casos por lo que esto solo serviria para animaciones(desplazamioentos)



*figura7{
    ...
}                   ##de fundionamiento similar a figura1 pero LA POSICION ES RELATIVA a la figura que lo contiene(lo que se busca es una forma facil de anidar o agrupar elementos), puede contener otra *figura si la figura uno cambiara de posicion al tratarse de posiciones relativas se desplazan todas juntas, por ejemplo un texto dentro de un circulo dentro de un cuadrado( si el tamaño de *figura7 fuese mucho mayor a figura 1 la taparia), si se diera una posicion relativa que superan los limites se toma el valor de ete ultimo.

---
# Más ejemplos:
### Ejemplo 1: Círculo Simple
- Entrada:
    ```C
    figura circulo1 {
    tipo(circulo);
    tamanio(r5);                # Radio de 5
    posicion(100, 150);         # Centro en (100, 150)
    relleno(azul);              # Color de relleno azul
    borde(negro, 2, trazo(sólido));  # Borde negro de grosor 2
    }
    ```
- Salida:
    ```SVG
    <svg width="300" height="300">
        <circle cx="100" cy="150" r="5" fill="blue" stroke="black" stroke-width="2"/>
    </svg>
    ```

### Ejemplo 2: Rectángulo con Borde
- Entrada:
    ```C
    figura rectangulo1 {
    tipo(rectangulo);
    tamanio(80, 40);            # Ancho 80, alto 40
    posicion(50, 50);           # Esquina superior izquierda en (50, 50)
    relleno(rojo);              # Color de relleno rojo
    borde(negro, 3, trazo(punteado));  # Borde negro de grosor 3, punteado
    }
    ```
- Salida:
    ```SVG
    <svg width="300" height="300">
        <rect x="50" y="50" width="80" height="40" fill="red" stroke="black" stroke-width="3" stroke-dasharray="5,5"/>
    </svg>
    ```

### Ejemplo 3: Línea
- Entrada:
    ```C
    figura linea1 {
        tipo(linea);
        tamanio(d10);               # Diámetro de 10
        posicion(10, 10);           # Posición inicial en (10, 10)
        relleno(transparente);      # Sin relleno
        borde(verde, 1, trazo(sólido));  # Borde verde de grosor 1
        }
    ```
- Salida:
    ```SVG
    <svg width="300" height="300">
        <line x1="10" y1="10" x2="20" y2="10" stroke="green" stroke-width="1"/>
    </svg>
    ```

### Ejemplo 4: Grupo de figuras
- Entrada:
    ```C
    grupo grupo1 = agrupar {
    figura rectangulo2 {
        tipo(rectangulo);
        tamanio(100, 50);        # Ancho 100, alto 50
        posicion(10, 10);        # Esquina superior izquierda en (10, 10)
        relleno(amarillo);       # Color de relleno amarillo
        borde(negro, 1, trazo(sólido));  # Borde negro de grosor 1
    }
    figura circulo2 {
        tipo(circulo);
        tamanio(r10);            # Radio de 10
        posicion(80, 30);        # Centro en (80, 30)
        relleno(verde);          # Color de relleno verde
    }
    }

    ```
- Salida:
    ```SVG
    <svg width="300" height="300">
        <rect x="10" y="10" width="100" height="50" fill="yellow" stroke="black" stroke-width="1"/>
        <circle cx="80" cy="30" r="10" fill="green"/>
    </svg>
    ```

### Ejemplo 5: Base y Copia de Figura
- Entrada:
    ```C
    base baseCirculo {
        tipo(circulo);
        tamanio(r10);               # Radio de 10
        relleno(azul);              # Color de relleno azul
    }

    figura circulo1 {
        figura baseCirculo;         # Usando la base
        posicion(50, 50);           # Centro en (50, 50)
    }

    figura circulo2 {
        figura baseCirculo;         # Usando la base
        posicion(100, 100);         # Centro en (100, 100)
        relleno(rojo);              # Cambia el color a rojo
    }
    ```
- Salida:
    ```SVG
    <svg width="300" height="300">
        <circle cx="50" cy="50" r="10" fill="blue"/>
        <circle cx="100" cy="100" r="10" fill="red"/>
    </svg>
    ```

### Ejemplo 6: Figura Relativa
- Entrada:
    ```C
    figura figuraPadre {
        tipo(rectangulo);
        tamanio(100, 100);          # Ancho 100, alto 100
        posicion(50, 50);           # Esquina superior izquierda en (50, 50)
        relleno(azul);              # Color de relleno azul
    }

    figura figuraHija {
        tipo(circulo);
        tamanio(r20);               # Radio de 20
        posicion(75, 75);           # Centro en (75, 75) relativo a figuraPadre
        relleno(amarillo);          # Color de relleno amarillo
        borde(rojo, 2, trazo(sólido));  # Borde rojo de grosor 2
    }
    ```
- Salida:
    ```SVG
    <svg width="300" height="300">
        <rect x="50" y="50" width="100" height="100" fill="blue"/>
        <circle cx="75" cy="75" r="20" fill="yellow" stroke="red" stroke-width="2"/>
    </svg>  
    ```

### Ejemplo 7: Varios Atributos con Espacios y Comentarios
- Entrada:
    ```C
    # Este es un ejemplo de múltiples figuras
    figura figura1 {
        tipo(cuadrado);
        tamanio(50, 50);            # Ancho y alto de 50
        posicion(10, 10);           # Esquina superior izquierda en (10, 10)
        relleno(verde);             # Color de relleno verde
    }

    figura figura2 {
        tipo(cuadrado);
        tamanio(30, 30);            # Ancho y alto de 30
        posicion(70, 10);           # Esquina superior izquierda en (70, 10)
        relleno(rojo);              # Color de relleno rojo
        borde(negro, 1, trazo(sólido));  # Borde negro de grosor 1
    }

    # Un círculo
    figura figura3 {
        tipo(circulo);
        tamanio(r15);               # Radio de 15
        posicion(100, 100);         # Centro en (100, 100)
        relleno(azul);              # Color de relleno azul
    }
    ```
- Salida:
    ```SVG
    <svg width="300" height="300">
        <rect x="10" y="10" width="50" height="50" fill="green"/>
        <rect x="70" y="10" width="30" height="30" fill="red" stroke="black" stroke-width="1"/>
        <circle cx="100" cy="100" r="15" fill="blue"/>
    </svg> 
    ```