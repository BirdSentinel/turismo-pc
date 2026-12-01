#include "mc_dir_frame.h"

int strcmp();

int heap_largest_free(McDirFrame *dir, char *name)
{
    int i;

    for (i = 0; i < 15; i++) {
        if (dir[i].state == 0x51 && strcmp(dir[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}
