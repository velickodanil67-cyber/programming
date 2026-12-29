#include "func.h"

int main(void)
{
    double *a = NULL;
    int n;

    if (read_array("input.txt", &a, &n) != 0)
    {
        printf("Read error\n");
        return -1;
    }

    quick_sort(a, 0, n - 1);

    if (write_array("output.txt", a, n) != 0)
    {
        printf("Write error\n");
        free(a);
        return -2;
    }

    free(a);
    return 0;
}
