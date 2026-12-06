CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address,undefined
SRC = $(wildcard src/*.c)
LIB_SRC = $(filter-out src/main.c, $(SRC))

library: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o library

run: library
	./library

test: tests/test_shelf.c $(LIB_SRC)
	$(CC) $(CFLAGS) -Isrc tests/test_shelf.c $(LIB_SRC) -o test_shelf
	./test_shelf

clean:
	rm -f library test_shelf

.PHONY: run test clean