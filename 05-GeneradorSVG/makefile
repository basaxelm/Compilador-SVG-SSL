main: main.o Scanner.o ParserNuevo.o GeneradorDeCodigoNuevo.o
	gcc -Wall -Wextra -o main main.o Scanner.o ParserNuevo.o GeneradorDeCodigoNuevo.o

main.o: main.c GeneradorDeCodigoNuevo.h ParserNuevo.h
	gcc -Wall -Wextra -c main.c

Scanner.o: Scanner.c Scanner.h
	gcc -Wall -Wextra -c Scanner.c

ParserNuevo.o: ParserNuevo.c ParserNuevo.h Scanner.h Figura.h ValoresPorDefecto.h
	gcc -Wall -Wextra -c ParserNuevo.c

GeneradorDeCodigoNuevo.o: GeneradorDeCodigoNuevo.c GeneradorDeCodigoNuevo.h
	gcc -Wall -Wextra -c GeneradorDeCodigoNuevo.c

clean:
	rm -f main main.o Scanner.o ParserNuevo.o GeneradorDeCodigoNuevo.o