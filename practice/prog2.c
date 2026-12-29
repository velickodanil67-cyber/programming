#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *fin;
    void *pntr;
    int *a;

    fin = fopen("address.txt", "r");
    if (fin == NULL)
    {
        printf("File open error\n");
        return -1;
    }

    if (fscanf(fin, "%p", &pntr) != 1)
    {
        printf("Read error\n");
        fclose(fin);
        return -1;
    }

    fclose(fin);

    a = pntr;
   
    printf("a[0] = %d\n", a[0]);

    return 0;
}