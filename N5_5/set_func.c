#include "set_func.h"
#include <limits.h>
#include <stdint.h>

int read_array(FILE *f, int **a, int *n)
{
    int count = 0;
    int scan;
    int i;
    int value;
    int *buf = NULL;

    if (f == NULL || a == NULL || n == NULL)
    {
        return -1;
    }
    *a = NULL;
    *n = 0;

    while ((scan = fscanf(f, "%d", &value)) == 1)
    {
        if (count == INT_MAX)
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

    if ((size_t)count > SIZE_MAX / sizeof(int))
    {
        return -2;
    }
    if (fseek(f, 0L, SEEK_SET) != 0)
    {
        return -1;
    }
    buf = malloc((size_t)count * sizeof(int));
    if (buf == NULL)
    {
        return -2;
    }
    for (i = 0; i < count; i++)
    {
        if (fscanf(f, "%d", &buf[i]) != 1)
        {
            free(buf);
            return -1;
        }
    }
    *a = buf;
    *n = count;
    return 0;
}

int is_subset(const int *a, int n, const int *b, int m)
{
    int i;
    int j;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (a[i] == b[j])
            {
                break;
            }
        }
        if (j == m)
        {
            return 0;
        }
    }
    return 1;
}

int compare_sets(const int *a, int n, const int *b, int m,
                 int *equal, int *proper_subset)
{
    int a_in_b;
    int b_in_a;

    if (n < 0 || m < 0 || (n > 0 && a == NULL) || (m > 0 && b == NULL) ||
        equal == NULL || proper_subset == NULL || equal == proper_subset)
    {
        return -1;
    }

    a_in_b = is_subset(a, n, b, m);
    b_in_a = is_subset(b, m, a, n);
    *equal = a_in_b && b_in_a;
    *proper_subset = a_in_b && !b_in_a;
    return 0;
}
