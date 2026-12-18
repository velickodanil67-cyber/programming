#include "set_func.h"

int main(void)
{
    FILE *fin, *fout;
    int *a = NULL, *b = NULL;
    int n = 0, m = 0;
    int equal, proper_subset;
    int status, written;

    fin = fopen("input_a.txt", "r");
    if (fin == NULL)
    {
        printf("File A open error\n");
        return -1;
    }
    status = read_array(fin, &a, &n);
    fclose(fin);
    if (status != 0)
    {
        printf("Read A error\n");
        return -1;
    }

    fin = fopen("input_b.txt", "r");
    if (fin == NULL)
    {
        printf("File B open error\n");
        free(a);
        return -1;
    }
    status = read_array(fin, &b, &m);
    fclose(fin);
    if (status != 0)
    {
        printf("Read B error\n");
        free(a);
        return -1;
    }

    status = compare_sets(a, n, b, m, &equal, &proper_subset);
    free(a);
    free(b);
    if (status != 0)
    {
        printf("Comparison error\n");
        return -1;
    }

    fout = fopen("output.txt", "w");
    if (fout == NULL)
    {
        printf("Output file error\n");
        return -1;
    }
    written = fprintf(fout, "equal = %d\nproper_subset = %d\n", equal, proper_subset);
    if (fclose(fout) != 0 || written < 0)
    {
        printf("Write error\n");
        return -1;
    }
    return 0;
}
