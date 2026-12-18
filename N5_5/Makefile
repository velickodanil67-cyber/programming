CFLAGS = -Wall -Wextra -Wpedantic -Werror

all: main_5.o set_func.o
	gcc main_5.o set_func.o && rm -f main_5.o set_func.o

main_5.o: main_5.c set_func.h
	gcc $(CFLAGS) -c main_5.c

set_func.o: set_func.c set_func.h
	gcc $(CFLAGS) -c set_func.c
