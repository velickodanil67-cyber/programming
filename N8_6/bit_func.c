#include "bit_func.h"

int highest_bit(unsigned int value, int *position)
{
    int pos = -1;

    if (position == NULL)
    {
        return -1;
    }
    while (value != 0u)
    {
        value >>= 1;
        pos++;
    }
    *position = pos;
    return 0;
}
