CC = gcc
CFLAGS = -Wall -ansi -pedantic -g
SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)

assembler: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

build/%.o: src/%.c $(wildcard src/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

test: assembler
	sh tests/run_tests.sh

clean:
	rm -rf build assembler

.PHONY: test clean
