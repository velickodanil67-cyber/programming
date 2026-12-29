#include "func.h"

int highest_bit(unsigned int value, int *position)
{
    if (value == 0) return -1;

    *position = 0;
    while (value > 1)
    {
        value >>= 1;
        (*position)++;
    }
    return 0;
}
