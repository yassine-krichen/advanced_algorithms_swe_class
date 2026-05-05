CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2
SRC = src/b_tree_simple.c src/b_tree_optimized.c
OBJ = $(SRC:.c=.o)

all: example tests

example: $(OBJ)	
	$(CC) $(CFLAGS) -o build/example examples/example_usage.c $(filter src/b_tree_%.o,$(OBJ))

tests: $(OBJ)
	$(CC) $(CFLAGS) -o build/simple_test tests/simple_test.c $(filter src/b_tree_%.o,$(OBJ))

clean:
	rm -f build/* *.o src/*.o

.PHONY: all clean example tests
