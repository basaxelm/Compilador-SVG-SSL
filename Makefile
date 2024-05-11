all: clean executable prog

executable: tablaDeConversion.o conversion.o
	gcc -o tablaDeConversion tablaDeConversion.o conversion.o

tablaDeConversion.o:
	gcc -c tablaDeConversion.c

conversion.o:
	gcc -c conversion.c

prog:
	./tablaDeConversion

clean: 
	rm -f *.o tablaDeConversion