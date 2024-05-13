all: clean executable prog test

executable: tablaDeConversion.o conversion.o conversionTest.o
	gcc -o tablaDeConversion tablaDeConversion.o conversion.o conversionTest.o

tablaDeConversion.o:
	gcc -c tablaDeConversion.c

conversion.o:
	gcc -c conversion.c
conversionTest.o:
	gcc -c conversionTest.c
prog:
	./tablaDeConversion
test: 
	./conversionTest

clean: 
	rm -f *.o tablaDeConversion*/
	rm -f *.o conversionTest*/