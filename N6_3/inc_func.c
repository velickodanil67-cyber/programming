#include "inc_func.h"
#include <limits.h>
#include <stdint.h>
#include <math.h>

int read_array(FILE *f, double **a, int *n)
{
    int count = 0;
    int scan;
    int i;
    double value;
    double *buf = NULL;

    if (f == NULL || a == NULL || n == NULL)
    {
        return -1;
    }
    *a = NULL;
    *n = 0;

    while ((scan = fscanf(f, "%lf", &value)) == 1)
    {
        if (count == INT_MAX || !isfinite(value))
        {
            return -1;
        }
        count++;
    }
    if (scan != EOF || ferror(f))
    {
        return -1;
    }
    if (count == 0)
    {
        return 0;
    }

    if ((size_t)count > SIZE_MAX / sizeof(double))
    {
        return -2;
    }
    if (fseek(f, 0L, SEEK_SET) != 0)
    {
        return -1;
    }
    buf = malloc((size_t)count * sizeof(double));
    if (buf == NULL)
    {
        return -2;
    }
    for (i = 0; i < count; i++)
    {
        if (fscanf(f, "%lf", &buf[i]) != 1 || !isfinite(buf[i]))
        {
            free(buf);
            return -1;
        }
    }
    *a = buf;
    *n = count;
    return 0;
}

int compress_increasing(double *a, int n, int *new_n)
{
    int read_idx = 0;
    int write_idx = 0;

    if (n < 0 || (n > 0 && a == NULL) || new_n == NULL)
    {
        return -1;
    }
    while (read_idx < n)
    {
        long double sum = a[read_idx];
        int count = 1;
        read_idx++;

        while (read_idx < n && a[read_idx] > a[read_idx - 1])
        {
            sum += a[read_idx];
            count++;
            read_idx++;
        }

        a[write_idx] = (double)(sum / count);
        write_idx++;
    }
    *new_n = write_idx;
    return 0;
}
