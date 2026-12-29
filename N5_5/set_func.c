#include "set_func.h"
#include <limits.h>

int read_array(const char *name, int **a, int *n)
{
    FILE *f = fopen(name, "r");
    int len = 0, capacity = 2, scan;
    int current, *buf, *tmp;

    if (f == NULL) return -1;
    buf = malloc((size_t)capacity * sizeof(int));
    if (buf == NULL)
    {
        fclose(f);
        return -2;
    }

    while ((scan = fscanf(f, "%d", &current)) == 1)
    {
        if (len == capacity)
        {
            if (capacity > INT_MAX / 2) break;
            capacity *= 2;
            tmp = realloc(buf, (size_t)capacity * sizeof(int));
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
    fclose(f);
    *a = buf;
    *n = len;
    return 0;
}

int is_subset(const int *a, int n, const int *b, int m)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            if (a[i] == b[j]) break;
        if (j == m) return 0;
    }
    return 1;
}

int compare_sets(const int *a, int n, const int *b, int m,
                 int *a_in_b, int *b_in_a)
{
    *a_in_b = is_subset(a, n, b, m);
    *b_in_a = is_subset(b, m, a, n);
    return 0;
}
