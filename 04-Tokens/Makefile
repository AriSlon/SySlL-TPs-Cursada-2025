programa: main.o scanner.o token.o
	gcc main.o scanner.o token.o -o programa

main.o: contrato.h main.c
	gcc -c main.c -o main.o

scanner.o: contrato.h scanner.c
	gcc -c scanner.c -o scanner.o

token.o: contrato.h token.c
	gcc -c token.c -o token.o

.PHONY: run clean

run: programa
	./programa

clean:
	@rm -f main.o scanner.o token.o programa