main: main.o Scanner.o ParserNuevo.o GeneradorDeCodigoNuevo.o SemanticoNuevo.o ManejadorDeErrores.o
	gcc -Wall -Wextra -o main main.o Scanner.o ParserNuevo.o GeneradorDeCodigoNuevo.o SemanticoNuevo.o ManejadorDeErrores.o

main.o: main.c GeneradorDeCodigoNuevo.h ParserNuevo.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c main.c

Scanner.o: Scanner.c Scanner.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c Scanner.c

ParserNuevo.o: ParserNuevo.c ParserNuevo.h Scanner.h Figura.h ValoresPorDefecto.h SemanticoNuevo.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c ParserNuevo.c

GeneradorDeCodigoNuevo.o: GeneradorDeCodigoNuevo.c GeneradorDeCodigoNuevo.h Figura.h
	gcc -Wall -Wextra -c GeneradorDeCodigoNuevo.c

SemanticoNuevo.o: SemanticoNuevo.c SemanticoNuevo.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c SemanticoNuevo.c

ManejadorDeErrores.o: ManejadorDeErrores.c ManejadorDeErrores.h Scanner.h ParserNuevo.h
	gcc -Wall -Wextra -c ManejadorDeErrores.c

clean:
	rm -f main main.o Scanner.o ParserNuevo.o GeneradorDeCodigoNuevo.o SemanticoNuevo.o ManejadorDeErrores.o