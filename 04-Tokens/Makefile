
tokenizador: main.o scanner.o token.o
	gcc main.o scanner.o token.o -o tokenizador

main.o: contrato.h main.c
	gcc -c main.c -o main.o

scanner.o: contrato.h scanner.c
	gcc -c scanner.c -o scanner.o

token.o: contrato.h token.c
	gcc -c token.c -o token.o

.PHONY: all run clean automata

run: tokenizador
	./tokenizador < ejemploTest.c

clean:
	@rm -f main.o scanner.o token.o tokenizador grafico.svg

automata:
	@dot -Tsvg automata.gv > grafico.svg