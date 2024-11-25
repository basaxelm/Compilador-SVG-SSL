main: main.o Scanner.o Parser.o GeneradorDeCodigo.o Semantico.o ManejadorDeErrores.o
	gcc -Wall -Wextra -o main main.o Scanner.o Parser.o GeneradorDeCodigo.o Semantico.o ManejadorDeErrores.o

main.o: main.c GeneradorDeCodigo.h Parser.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c main.c

Scanner.o: Scanner.c Scanner.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c Scanner.c

Parser.o: Parser.c Parser.h Scanner.h Figura.h ValoresPorDefecto.h Semantico.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c Parser.c

GeneradorDeCodigo.o: GeneradorDeCodigo.c GeneradorDeCodigo.h Figura.h
	gcc -Wall -Wextra -c GeneradorDeCodigo.c

Semantico.o: Semantico.c Semantico.h ManejadorDeErrores.h
	gcc -Wall -Wextra -c Semantico.c

ManejadorDeErrores.o: ManejadorDeErrores.c ManejadorDeErrores.h Scanner.h Parser.h
	gcc -Wall -Wextra -c ManejadorDeErrores.c

clean:
	rm -f main main.o Scanner.o Parser.o GeneradorDeCodigo.o Semantico.o ManejadorDeErrores.o