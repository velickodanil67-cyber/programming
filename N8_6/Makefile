CFLAGS = -Wall -Wextra -Wpedantic -Werror

all: main_6.o bit_func.o
	gcc main_6.o bit_func.o && rm -f main_6.o bit_func.o

main_6.o: main_6.c bit_func.h
	gcc $(CFLAGS) -c main_6.c

bit_func.o: bit_func.c bit_func.h
	gcc $(CFLAGS) -c bit_func.c
