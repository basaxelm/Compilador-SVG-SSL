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