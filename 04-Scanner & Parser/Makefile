CC = gcc
OBJ = main.o scanner.o parser.o

scanner: $(OBJ)
	$(CC) $(OBJ) -o scanner

main.o: main.c token.h
	$(CC) -c main.c

scanner.o: scanner.c token.h
	$(CC) -c scanner.c

parser.o: parser.c token.h
	$(CC) -c parser.c

clean:
	rm -f *.o scanner

all: scanner

run: scanner
	./scanner.exe < test.c > res.txt