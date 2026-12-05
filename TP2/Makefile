CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -pedantic -O2
SRC     = src/data.c src/texto.c src/cliente.c src/regras.c src/heap_max.c src/fila_prioridades.c
HDR     = $(wildcard src/*.h)

all: fila testes

fila: $(SRC) src/main.c $(HDR)
	$(CC) $(CFLAGS) -o $@ $(SRC) src/main.c

testes: $(SRC) tests/testes.c $(HDR)
	$(CC) $(CFLAGS) -Isrc -o $@ $(SRC) tests/testes.c

test: testes
	./testes

clean:
	rm -f fila testes fila.exe testes.exe

.PHONY: all test clean
