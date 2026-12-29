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

    remove_above_mean(a, &n);

    if (write_array("output.txt", a, n) != 0)
    {
        printf("Write error\n");
        free(a);
        return -2;
    }

    free(a);
    return 0;
}
