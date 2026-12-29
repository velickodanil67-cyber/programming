#include "sort_func.h"

int main(void)
{
    int *a = NULL;
    int n;

    if (read_array("input.txt", &a, &n) != 0)
    {
        printf("Read error\n");
        return -1;
    }
    if (test_sort(a, n) != 0)
    {
        printf("Sort or timer error. Check that max - min + 1 <= %d.\n", MAX_RANGE);
        free(a);
        return -2;
    }
    if (write_array("output.txt", a, n) != 0)
    {
        printf("Write error\n");
        free(a);
        return -3;
    }
    free(a);

    n = RANDOM_LEN;
    a = malloc((size_t)n * sizeof(int));
    if (a == NULL)
    {
        printf("Memory error\n");
        return -4;
    }
    srand((unsigned int)time(NULL));
    generate(a, n);
    if (test_sort(a, n) != 0)
    {
        printf("Random test error\n");
        free(a);
        return -5;
    }
    free(a);
    return 0;
}
