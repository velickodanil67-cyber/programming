#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>

int read_array(const char *name, double **a, int *n);
int write_array(const char *name, const double *a, int n);
void remove_above_mean(double *a, int *n);

#endif
