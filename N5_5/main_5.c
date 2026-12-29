#include "set_func.h"

int main(void)
{
    int *a = NULL, *b = NULL;
    int n, m, a_in_b, b_in_a;
    FILE *f;

    if (read_array("input_a.txt", &a, &n) != 0)
    {
        printf("Cannot read input_a.txt\n");
        return -1;
    }

    if (read_array("input_b.txt", &b, &m) != 0)
    {
        printf("Cannot read input_b.txt\n");
        free(a);
        return -1;
    }

    if (compare_sets(a, n, b, m, &a_in_b, &b_in_a) != 0)
    {
        printf("Comparison failed\n");
        free(a);
        free(b);
        return -1;
    }
    free(a);
    free(b);

    f = fopen("output.txt", "w");
    if (f == NULL)
    {
        printf("Cannot open output.txt\n");
        return -1;
    }

    fprintf(f, "Is A a subset of B? %d\n", a_in_b);
    fprintf(f, "Is B a subset of A? %d\n", b_in_a);
    fprintf(f, "Are A and B equal? %d\n", a_in_b && b_in_a);
    fprintf(f, "Is A a proper subset of B? %d\n", a_in_b && !b_in_a);

    if (ferror(f))
    {
        printf("Cannot write to output.txt\n");
        fclose(f);
        return -1;
    }
    if (fclose(f) != 0)
    {
        printf("Cannot close output.txt\n");
        return -1;
    }
    return 0;
}
