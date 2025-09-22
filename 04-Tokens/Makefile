EXEC = tokenizador
SRCS = main.c scanner.c token.c
INPUT = ejemplo.c
OUTPUT = resultado.txt
AUTOMATA_SRC = automata.gv
AUTOMATA_OUT = automata.svg

AUTOMATA_SRC = automata.gv
.PHONY: all run clean automata

all: $(EXEC)

$(EXEC):  main.c scanner.c token.c contrato.h
	gcc $(SRCS) -o $(EXEC)

run: $(EXEC)
	./$(EXEC) < $(INPUT) > $(OUTPUT)

automata:
	dot -Tsvg $(AUTOMATA_SRC) > $(AUTOMATA_OUT)

clean:
	@rm -f $(EXEC)