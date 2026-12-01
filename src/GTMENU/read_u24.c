#include "read_u24.h"

unsigned char *read_u24_le(unsigned char *src, int *value)
{
    unsigned char low, mid;
    int lo16;

    low = *src;
    *value = low;
    src++;
    mid = *src;
    src++;
    lo16 = (mid << 8) | low;
    *value = lo16;
    *value = (*src << 16) | lo16;
    return src + 1;
}
