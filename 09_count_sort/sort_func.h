#ifndef SORT_FUNC_H
#define SORT_FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RANDOM_LEN 1000000
#define MAX_ARRAY_VALUE 100
#define MAX_RANGE 1000000

int read_array(const char *name, int **a, int *n);
int write_array(const char *name, const int *a, int n);
int count_sort(int *a, int n);
void generate(int *a, int n);
int sort_check(const int *a, int n);
int test_sort(int *a, int n);

#endif
