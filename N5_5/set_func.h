#ifndef SET_FUNC_H
#define SET_FUNC_H

#include <stdio.h>
#include <stdlib.h>

int read_array(FILE *f, int **a, int *n);
int is_subset(const int *a, int n, const int *b, int m);
int compare_sets(const int *a, int n, const int *b, int m,
                 int *equal, int *proper_subset);

#endif
