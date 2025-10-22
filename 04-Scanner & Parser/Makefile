
tokenizador: 1main.o 2scanner.o 3token.o 4comentador.o
	gcc 1main.o 2scanner.o 3token.o 4comentador.o -o tokenizador

1main.o: contrato.h main.c
	gcc -c main.c -o 1main.o

2scanner.o: contrato.h scanner.c
	gcc -c scanner.c -o 2scanner.o

3token.o: contrato.h token.c
	gcc -c token.c -o 3token.o

4comentador.o: contrato.h comentador.c
	gcc -c comentador.c -o 4comentador.o

.PHONY: all run clear automata

run: tokenizador
	./tokenizador < ejemplo.c > 5resultado.c

clear:
	@rm -f 1main.o 2scanner.o 3token.o 4comentador.o tokenizador grafico.svg

automata:
	@dot -Tsvg automata.gv > grafico.svg