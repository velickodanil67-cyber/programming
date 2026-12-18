#include "inc_func.h"

int main(void)
{
    FILE *fin, *fout;
    double *a = NULL;
    int n = 0, new_n = 0;
    int status, i;

    fin = fopen("input.txt", "r");
    if (fin == NULL)
    {
        printf("File open error\n");
        return -1;
    }
    status = read_array(fin, &a, &n);
    fclose(fin);
    if (status != 0)
    {
        printf("Read error\n");
        return -1;
    }

    if (compress_increasing(a, n, &new_n) != 0)
    {
        printf("Calculation error\n");
        free(a);
        return -1;
    }

    fout = fopen("output.txt", "w");
    if (fout == NULL)
    {
        printf("Output file error\n");
        free(a);
        return -1;
    }
    for (i = 0; i < new_n; i++)
    {
        if (fprintf(fout, "%.6f\n", a[i]) < 0)
        {
            printf("Write error\n");
            fclose(fout);
            free(a);
            return -1;
        }
    }
    free(a);
    if (fclose(fout) != 0)
    {
        printf("Write error\n");
        return -1;
    }
    return 0;
}
