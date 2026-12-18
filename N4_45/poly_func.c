#include "poly_func.h"
#include <stdint.h>

int read_array(FILE *f, double **a, int *n)
{
    int len = 0;
    int i = 0;
    double *buf = NULL;

    *a = NULL;
    *n = 0;

    if (fscanf(f, "%d", &len) != 1 || len < 0)
    {
        return -1;
    }

    if (len == 0)
    {
        return 0;
    }

    if ((size_t)len > SIZE_MAX / sizeof(double))
    {
        return -2;
    }

    buf = malloc((size_t)len * sizeof(double));
    if (buf == NULL)
    {
        return -2;
    }

    for (i = 0; i < len; i++)
    {
        if (fscanf(f, "%lf", &buf[i]) != 1)
        {
            free(buf);
            return -1;
        }
    }

    *a = buf;
    *n = len;
    return 0;
}

int calc_poly(const double *a, int n, double x, double *res, double *deriv)
{
    double p = 0.0;
    double dp = 0.0;
    int i = 0;

    if (n < 0 || (n > 0 && a == NULL) || res == NULL || deriv == NULL || res == deriv)
    {
        return -1;
    }

    for (i = n - 1; i >= 0; i--)
    {
        dp = dp * x + p;
        p = p * x + a[i];
    }

    *res = p;
    *deriv = dp;
    return 0;
}
