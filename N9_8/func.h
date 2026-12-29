#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>

#define MAX_RANGE 1000000

int read_array(const char *name, int **a, int *n);
int write_array(const char *name, const int *a, int n);
int count_sort(int *a, int n);

#endif
