CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -Iinclude
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
TARGET = biblioteca

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: $(TARGET)
	$(CC) $(CFLAGS) -o tests/test_dominio tests/test_dominio.c $(filter-out src/main.o,$(OBJ))
	./tests/test_dominio

clean:
	rm -f src/*.o $(TARGET) tests/test_dominio tests/test_dominio.exe $(TARGET).exe

.PHONY: all test clean
