#include "func.h"

int main(void)
{
    int *a = NULL;
    int n;

    if (read_array("input.txt", &a, &n) != 0)
    {
        printf("Read error\n");
        return -1;
    }

    if (count_sort(a, n) != 0)
    {
        printf("Sort error\n");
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
    return 0;
}
