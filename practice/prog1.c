#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *fout;
    int *a;

    a = malloc(3 * sizeof(int));
    if (a == NULL)
    {
        printf("Memory error\n");
        return -1;
    }

    a[0] = 10;
    a[1] = 20;
    a[2] = 30;

    fout = fopen("address.txt", "w");
    if (fout == NULL)
    {
        printf("File open error\n");
        free(a);
        return -1;
    }

    if (fprintf(fout, "%p\n", (void *)a) < 0)
    {
        printf("Write error\n");
        fclose(fout);
        free(a);
        return -1;
    }

    fclose(fout);

    while (1)
    {
    }

    return 0;
}