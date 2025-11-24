OBJ = main.o scanner.o parser.o

scanner: $(OBJ)
	@gcc $(OBJ) -o scanner

main.o: main.c token.h
	@gcc -c main.c

scanner.o: scanner.c token.h
	@gcc -c scanner.c

parser.o: parser.c token.h
	@gcc -c parser.c

clean:
	rm -f *.o scanner

all: scanner

run: scanner
	./scanner.exe < ejemplo.c > res.txt

automata:
	dot -Tsvg automata.gv > grafico.svg