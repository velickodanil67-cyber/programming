#ifndef POLY_FUNC_H
#define POLY_FUNC_H

#include <stdio.h>
#include <stdlib.h>

int read_array(FILE *f, double **a, int *n);
int calc_poly(const double *a, int n, double x, double *res, double *deriv);

#endif
