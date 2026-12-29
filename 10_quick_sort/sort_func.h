#ifndef SORT_FUNC_H
#define SORT_FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RANDOM_LEN 1000000
#define MAX_ARRAY_VALUE 100

int read_array(const char *name, double **a, int *n);
int write_array(const char *name, const double *a, int n);
int quick_sort(double *a, int left, int right);
void generate(double *a, int n);
int sort_check(const double *a, int n);
int test_sort(double *a, int n);

#endif
