#include "poly_func.h"

int main(void)
{
    FILE *fin = NULL;
    FILE *fout = NULL;
    double *a = NULL;
    int n = 0;
    int written = 0;
    double x = 0.0;
    double res = 0.0;
    double deriv = 0.0;

    printf("Enter x: ");
    if (scanf("%lf", &x) != 1)
    {
        printf("Input error\n");
        return -1;
    }

    fin = fopen("input_data.txt", "r");
    if (fin == NULL)
    {
        printf("File open error\n");
        return -1;
    }

    if (read_array(fin, &a, &n) != 0)
    {
        printf("Read error\n");
        fclose(fin);
        return -1;
    }
    fclose(fin);

    if (calc_poly(a, n, x, &res, &deriv) != 0)
    {
        printf("Calculation error\n");
        free(a);
        return -1;
    }

    fout = fopen("output_data.txt", "w");
    if (fout == NULL)
    {
        printf("Output file error\n");
        free(a);
        return -1;
    }

    written = fprintf(fout, "P(x) = %f\nP'(x) = %f\n", res, deriv);
    if (fclose(fout) != 0 || written < 0)
    {
        printf("Write error\n");
        free(a);
        return -1;
    }

    free(a);
    return 0;
}
