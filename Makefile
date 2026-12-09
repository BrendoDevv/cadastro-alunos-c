CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2

all: cadastro

cadastro: src/main.c src/alunos.c src/alunos.h
	$(CC) $(CFLAGS) -o cadastro src/main.c src/alunos.c

test: tests/test_alunos.c src/alunos.c src/alunos.h
	$(CC) $(CFLAGS) -o test_alunos tests/test_alunos.c src/alunos.c -lm
	./test_alunos

clean:
	rm -f cadastro test_alunos alunos.dat

.PHONY: all test clean
