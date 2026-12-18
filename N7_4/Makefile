CFLAGS = -Wall -Wextra -Wpedantic -Werror

all: main_4.o mean_func.o
	gcc main_4.o mean_func.o && rm -f main_4.o mean_func.o

main_4.o: main_4.c mean_func.h
	gcc $(CFLAGS) -c main_4.c

mean_func.o: mean_func.c mean_func.h
	gcc $(CFLAGS) -c mean_func.c
