CC = gcc

all: a.out

a.out: main.o func.o
	$(CC) main.o func.o -o a.out

main.o: main.c func.h
	$(CC) -c main.c

func.o: func.c func.h
	$(CC) -c func.c

clean:
	rm -f main.o func.o a.out

.PHONY: all clean
