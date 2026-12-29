#include "sort_func.h"
#include <limits.h>
#include <math.h>

int read_array(const char *name, double **a, int *n)
{
    FILE *f = fopen(name, "r");
    int len = 0, capacity = 2, scan;
    double current, *buf, *tmp;

    if (f == NULL) return -1;
    buf = malloc((size_t)capacity * sizeof(double));
    if (buf == NULL)
    {
        fclose(f);
        return -1;
    }

    while ((scan = fscanf(f, "%lf", &current)) == 1)
    {
        if (!isfinite(current)) break;
        if (len == capacity)
        {
            if (capacity > INT_MAX / 2) break;
            capacity *= 2;
            tmp = realloc(buf, (size_t)capacity * sizeof(double));
            if (tmp == NULL) break;
            buf = tmp;
        }
        buf[len] = current;
        len++;
    }
    if (scan != EOF || ferror(f))
    {
        free(buf);
        fclose(f);
        return -1;
    }
    if (fclose(f) != 0)
    {
        free(buf);
        return -1;
    }
    *a = buf;
    *n = len;
    return 0;
}

int write_array(const char *name, const double *a, int n)
{
    FILE *f = fopen(name, "w");
    int i;

    if (f == NULL) return -1;
    for (i = 0; i < n; i++)
        if (fprintf(f, "%.17g\n", a[i]) < 0) break;
    if (fclose(f) != 0) return -1;
    if (i < n) return -1;
    return 0;
}

int quick_sort(double *a, int left, int right)
{
    int i, j;
    double pivot, temp;

    if (left < 0 || (left <= right && a == NULL)) return -1;
    if (left >= right) return 0;

    i = left;
    j = right;
    pivot = a[left + (right - left) / 2];
    while (i <= j)
    {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j)
        {
            temp = a[i];
            a[i] = a[j];
            a[j] = temp;
            i++;
            j--;
        }
    }

    if (quick_sort(a, left, j) != 0) return -1;
    if (quick_sort(a, i, right) != 0) return -1;
    return 0;
}

void generate(double *a, int n)
{
    int i;

    for (i = 0; i < n; i++)
        a[i] = rand() % (2 * MAX_ARRAY_VALUE + 1) - MAX_ARRAY_VALUE;
}

int sort_check(const double *a, int n)
{
    int i;

    for (i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

int test_sort(double *a, int n)
{
    clock_t start, finish;

    start = clock();
    if (quick_sort(a, 0, n - 1) != 0) return -1;
    finish = clock();
    if (start == (clock_t)-1 || finish == (clock_t)-1) return -1;
    if (!sort_check(a, n)) return -1;
    printf("Sorted %d elements in %.6f seconds\n", n,
           ((double)finish - (double)start) / CLOCKS_PER_SEC);
    return 0;
}
