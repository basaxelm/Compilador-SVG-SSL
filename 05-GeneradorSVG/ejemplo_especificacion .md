![alt text](image.png)

```
figura tituloPrincipal{
    tipo(texto, "Grafica SVG");
    tamanio(20);
    posicion(10, 10);
}

base numerosEjeY{
    tipo(texto, _);
    tamanio(10);
    posicion(10, _);
}

numeroEjeY nombreEje{tipo(&,"uds");posicion(&,40)}
numeroEjeY numero100{tipo(&,"100");posicion(&,60)}
numeroEjeY numero100{tipo(&,"80");posicion(&,80)}
numeroEjeY numero100{tipo(&,"60");posicion(&,100)}
numeroEjeY numero100{tipo(&,"40");posicion(&,120)}
numeroEjeY numero100{tipo(&,"20");posicion(&,140)}
numeroEjeY numero100{tipo(&,"0");posicion(&,160)}

base mesesEjeX{
    tipo(texto, _);
    tamanio(10);
    posicion(_, 170);
}

mesesEjeX mesEnero{tipo(&,"Ene");posicion(50,&)}
mesesEjeX mesFebrero{tipo(&,"Feb");posicion(110,&)}
mesesEjeX mesEnero{tipo(&,"Mar");posicion(170,&)}
mesesEjeX meses{tipo(&,"Meses");posicion(230,&)}



base idColor{
    tipo(cuadrado);
    tamanio(10);
    posicion(_,40);
    relleno(_);
    contenido(_);
}

base idTexto{
    tipo(texto,_);
    tamanio(10);
    posicion(10,0)
}

idTexto *serie1{tipo(&,"Serie 1")}
idTexto *serie2{tipo(&,"Serie 2")}
idTexto *serie3{tipo(&,"Serie 3")}

idColor idAzul{posicion(50,&);relleno(blue);contenido(*serie1)}
idColor idRojo{posicion(50,&); relleno(red); contenido(*serie2)}
idColor idVerde{posicion(50,&);relleno(green);contenido(*serie3)}

base columna{
    tipo(rectangulo);
    tamanio(20,_);
    posicion(_,_);
    relleno(_);
    contenido(_);
}

base rectTexto{
    tipo(texto, _,_);
    tamanio(5);
    posicion(5,-10);
}

rectTexto *primero{tipo(&,"40",blue)}
rectTexto *segundo{tipo(&,"50",red)}
rectTexto *tercero{tipo(&,"25",green)}
rectTexto *cuarto{tipo(&,"90",blue)}
rectTexto *quinto{tipo(&,"65",red)}
rectTexto *sexto{tipo(&,"33",green)}
rectTexto *septimo{tipo(&,"100",blue)}
rectTexto *octavo{tipo(&,"78",red)}
rectTexto *noveno{tipo(&,"22",green)}

columna eneroAzul{tamanio(&,40);posicion(30,130);relleno(blue);contenido(*primero)}
columna eneroRojo{tamanio(&,50);posicion(50,120);relleno(red);contenido(*segundo)}
columna eneroVerde{tamanio(&,25);posicion(70,145);relleno(green);contenido(*tercero)}
columna febreroAzul{tamanio(&,90);posicion(90,80);relleno(blue);contenido(*cuarto)}
columna febreroRojo{tamanio(&,65);posicion(100,105);relleno(red);contenido(*quinto)}
columna febreroVerde{tamanio(&,33);posicion(130,137);relleno(green);contenido(*sexto)}
columna marzoAzul{tamanio(&,100);posicion(150,70);relleno(blue);contenido(*septimo)}
columna marzoRojo{tamanio(&,78);posicion(170,92);relleno(red);contenido(*octavo)}
columna marzoVerde{tamanio(&,22);posicion(190,148);relleno(green);contenido(*noveno)}

base linH{
    tipo(linea);
    tamanio(&);         #grosor por defecto
    posicion((30,_),(21,_))
}

linH a{posicion((&,70),(&,70))}
linH b{posicion((&,80),(&,80))}
linH c{posicion((&,90),(&,90))}
linH d{posicion((&,100),(&,100))}
linH e{posicion((&,110),(&,110))}
linH f{posicion((&,120),(&,120))}
linH g{posicion((&,130),(&,130))}
linH h{posicion((&,140),(&,140))}
linH i{posicion((&,150),(&,150))}
linH j{posicion((&,160),(&,160))}
linH k{posicion((&,170),(&,170))}

base linV{
    tipo(linea);
    tamanio(&);
    posicion((_,70),(_,170));
}

linV l{posicion((30,&),(30,&))}
linV m{posicion((90,&),(90,&))}
linV n{posicion((150,&),(150,&))}
```

