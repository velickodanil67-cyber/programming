#include "func.h"

int read_array(const char *name, double **a, int *n)
{
    FILE *f = fopen(name, "r");
    double x, *buf = NULL;
    int i, len = 0, scan;

    if (f == NULL) return -1;

    while ((scan = fscanf(f, "%lf", &x)) == 1)
        len++;
    if (scan != EOF || ferror(f))
    {
        fclose(f);
        return -1;
    }

    rewind(f);
    if (len > 0)
    {
        buf = malloc((size_t)len * sizeof(double));
        if (buf == NULL)
        {
            fclose(f);
            return -1;
        }
    }

    for (i = 0; i < len; i++)
    {
        if (fscanf(f, "%lf", &buf[i]) != 1)
        {
            free(buf);
            fclose(f);
            return -1;
        }
    }

    fclose(f);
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
    {
        if (i > 0) fprintf(f, " ");
        fprintf(f, "%.17g", a[i]);
    }

    if (ferror(f))
    {
        fclose(f);
        return -1;
    }
    return fclose(f);
}

void quick_sort(double *a, int left, int right)
{
    int i = left, j = right;
    double pivot, temp;

    if (left >= right) return;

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

    quick_sort(a, left, j);
    quick_sort(a, i, right);
}
