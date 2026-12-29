#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>

int read_array(const char *name, double **a, int *n);
int write_array(const char *name, const double *a, int n);
void quick_sort(double *a, int left, int right);

#endif
