CC = gcc

all: TablaDeConversion ConversionTest run clean

run: TablaDeConversion ConversionTest
	./TablaDeConversion
	./ConversionTest

TablaDeConversion: tablaDeConversion.o conversion.o
	$(CC) tablaDeConversion.o conversion.o -o TablaDeConversion

ConversionTest: conversionTest.o conversion.o
	$(CC) conversionTest.o conversion.o -o ConversionTest

tablaDeConversion.o: tablaDeConversion.c conversion.h
	$(CC) -c tablaDeConversion.c

conversionTest.o: conversionTest.c conversion.h
	$(CC) -c conversionTest.c

conversion.o: conversion.c conversion.h
	$(CC) -c conversion.c

clean:
	rm -f *.o tablaDeConversion conversionTest
