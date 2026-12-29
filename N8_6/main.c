#include "func.h"

int main(void)
{
    int number, position;

    printf("Enter an integer: ");
    if (scanf("%d", &number) != 1)
    {
        printf("Input error\n");
        return -1;
    }

    if (highest_bit((unsigned int)number, &position) != 0)
        printf("No set bit\n");
    else
        printf("Position = %d\n", position);

    return 0;
}
