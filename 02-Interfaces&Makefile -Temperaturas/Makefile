Conversion: Conversion.o TablasDeConversion.o ConversionTest.o
	gcc Conversion.o TablasDeConversion.o ConversionTest.o -o Conversion

Conversion.o: Conversion.h Conversion.c
	gcc -c Conversion.c -o Conversion.o

ConversionTest.o : Conversion.h ConversionTest.c
	gcc -c ConversionTest.c -o ConversionTest.o

TablasDeConversion.o : Conversion.h TablasDeConversion.c
	gcc -c TablasDeConversion.c -o TablasDeConversion.o

.PHONY : run clean

run : Conversion 
	./Conversion
	@make clean

clean :
	@rm -f Conversion.o ConversionTest.o TablasDeConversion.o Conversion.exe