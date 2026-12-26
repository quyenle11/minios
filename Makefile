CC = gcc
CFLAGS = -Wall -Iinclude
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, build/%.o, $(SRC))

minios: $(OBJ)
	$(CC) $(CFLAGS) -pthread -o minios $(OBJ)

build/%.o: src/%.c $(wildcard include/*.h)
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f minios build/*.o