CFLAGS = -Wall -Wextra -Wpedantic -Werror

all: main_3.o inc_func.o
	gcc main_3.o inc_func.o && rm -f main_3.o inc_func.o

main_3.o: main_3.c inc_func.h
	gcc $(CFLAGS) -c main_3.c

inc_func.o: inc_func.c inc_func.h
	gcc $(CFLAGS) -c inc_func.c
