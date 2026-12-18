#ifndef INC_FUNC_H
#define INC_FUNC_H

#include <stdio.h>
#include <stdlib.h>

int read_array(FILE *f, double **a, int *n);
int compress_increasing(double *a, int n, int *new_n);

#endif
