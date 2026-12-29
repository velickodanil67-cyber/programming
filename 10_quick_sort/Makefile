all: main_10.o sort_func.o
	gcc main_10.o sort_func.o && rm -f main_10.o sort_func.o

main_10.o: main_10.c sort_func.h
	gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -c main_10.c

sort_func.o: sort_func.c sort_func.h
	gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -c sort_func.c

clean:
	rm -f a.out main_10.o sort_func.o

.PHONY: all clean
