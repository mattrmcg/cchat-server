CC = gcc
CFLAGS = -Wall -g
TARGET = server

build: main.o
	$(CC) $(CFLAGS) -o build/$(TARGET) build/main.o

main.o: src/main.c
	$(CC) $(CFLAGS) -o build/main.o -c src/main.c

.PHONY: clean
clean:
	rm -f build/$(TARGET) build/*.o