#include "func.h"

int read_array(const char *name, int **a, int *n)
{
    FILE *f = fopen(name, "r");
    int x, *buf = NULL;
    int i, len = 0, scan;

    if (f == NULL) return -1;

    while ((scan = fscanf(f, "%d", &x)) == 1)
        len++;
    if (scan != EOF || ferror(f))
    {
        fclose(f);
        return -1;
    }

    rewind(f);
    if (len > 0)
    {
        buf = malloc((size_t)len * sizeof(int));
        if (buf == NULL)
        {
            fclose(f);
            return -1;
        }
    }

    for (i = 0; i < len; i++)
    {
        if (fscanf(f, "%d", &buf[i]) != 1)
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

int write_array(const char *name, const int *a, int n)
{
    FILE *f = fopen(name, "w");
    int i;

    if (f == NULL) return -1;

    for (i = 0; i < n; i++)
    {
        if (i > 0) fprintf(f, " ");
        fprintf(f, "%d", a[i]);
    }

    if (ferror(f))
    {
        fclose(f);
        return -1;
    }
    return fclose(f);
}

int count_sort(int *a, int n)
{
    int min, max, i, j, k = 0;
    long long range;
    int *count;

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
        a[i] = rand() % 201 - 100;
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
    if (count_sort(a, n) != 0)
    {
        printf("Count sort error: check range and memory\n");
        return -1;
    }
    finish = clock();

    if (!sort_check(a, n))
    {
        printf("Not sorted\n");
        return -1;
    }
    if (start == (clock_t)-1 || finish == (clock_t)-1)
    {
        printf("Timer error\n");
        return -1;
    }

    printf("%d elements, sorted, %.6f seconds\n", n,
           ((double)finish - (double)start) / CLOCKS_PER_SEC);
    return 0;
}
