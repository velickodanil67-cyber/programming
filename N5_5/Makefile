CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror

all: a.out

a.out: main_5.o set_func.o
	$(CC) main_5.o set_func.o -o a.out

main_5.o: main_5.c set_func.h
	$(CC) $(CFLAGS) -c main_5.c

set_func.o: set_func.c set_func.h
	$(CC) $(CFLAGS) -c set_func.c

clean:
	rm -f a.out main_5.o set_func.o
