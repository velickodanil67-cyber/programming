all: main_45.o poly_func.o
	gcc main_45.o poly_func.o && rm -f main_45.o poly_func.o

main_45.o: main_45.c poly_func.h
	gcc -c main_45.c

poly_func.o: poly_func.c poly_func.h
	gcc -c poly_func.c
