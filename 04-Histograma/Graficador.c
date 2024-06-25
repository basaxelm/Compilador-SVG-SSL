#include <stdio.h>
#include "histograma.h"
#include "graficador.h"

void graficar_histograma_horizontal(int *palabras){
    int i, j = 0;
    for(i = 1; i <= MAXIMA_LONGITUD; i++){ 
            printf("\n%d\t", i);
            for(j = 0; j < palabras[i]; j++)
                printf("*"); 

            if (palabras[i] == 0)
                printf(" ");   
    }
}

void graficar_histograma_vertical(int *palabras){
    int i, j, maximo = 0;

    maximo = palabras[1];

	for(i = 1; i <= MAXIMA_LONGITUD; i++){
		if (palabras[i] > maximo)
			maximo = palabras[i];
	}
	
	for (i = maximo; i > 0; i--){
		for(j = 1; j <= MAXIMA_LONGITUD; j++){
			if(palabras[j] >= i)
				printf("*\t");
            else
                printf("\t");
		}
		printf("\n");
	}
	
	for(i = 1; i <= MAXIMA_LONGITUD; i++)
		printf("%d\t", i);
}