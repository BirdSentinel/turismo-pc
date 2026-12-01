#include "system_dat.h"

void *get_carcode_entry(int a0)
{
    int off = a0 * 6 + 32;
    return carcode_table + off;
}
