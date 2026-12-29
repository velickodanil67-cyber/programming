#include "sort_func.h"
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
        return -1;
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
    if (fclose(f) != 0)
    {
        free(buf);
        return -1;
    }
    *a = buf;
    *n = len;
    return 0;
}

int write_array(const char *name, const int *a, int n)
{
    FILE *f = fopen(name, "w");
    int i;

    if (f == NULL) return -1;
    for (i = 0; i < n; i++)
        if (fprintf(f, "%d\n", a[i]) < 0) break;
    if (fclose(f) != 0) return -1;
    if (i < n) return -1;
    return 0;
}

int count_sort(int *a, int n)
{
    int min, max, i, j, k = 0;
    long long range;
    int *count;

    if (n < 0 || (n > 0 && a == NULL)) return -1;
    if (n < 2) return 0;
    min = max = a[0];
    for (i = 1; i < n; i++)
    {
        if (a[i] < min) min = a[i];
        if (a[i] > max) max = a[i];
    }
    range = (long long)max - min + 1;
    if (range > MAX_RANGE) return -1;

    count = calloc((size_t)range, sizeof(int));
    if (count == NULL) return -1;

    for (i = 0; i < n; i++)
        count[a[i] - min]++;
    for (i = 0; i < range; i++)
        for (j = 0; j < count[i]; j++)
            a[k++] = min + i;

    free(count);
    return 0;
}

void generate(int *a, int n)
{
    int i;

    for (i = 0; i < n; i++)
        a[i] = rand() % (2 * MAX_ARRAY_VALUE + 1) - MAX_ARRAY_VALUE;
}

int sort_check(const int *a, int n)
{
    int i;

    for (i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

int test_sort(int *a, int n)
{
    clock_t start, finish;

    start = clock();
    if (count_sort(a, n) != 0) return -1;
    finish = clock();
    if (start == (clock_t)-1 || finish == (clock_t)-1) return -1;
    if (!sort_check(a, n)) return -1;
    printf("Sorted %d elements in %.6f seconds\n", n,
           ((double)finish - (double)start) / CLOCKS_PER_SEC);
    return 0;
}
