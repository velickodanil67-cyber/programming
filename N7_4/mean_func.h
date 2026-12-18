#ifndef MEAN_FUNC_H
#define MEAN_FUNC_H

#include <stdio.h>
#include <stdlib.h>

int read_array(FILE *f, double **a, int *n);
int remove_above_mean(double *a, int n, int *new_n);

#endif
