#include "resource_name_index.h"

void build_resource_name_index(ResourceNameIndex *index, char *buf)
{
    char *p;
    int count = 0;
    char c;

    for (p = buf; (c = *p) != 0; p++) {
        if (c == '\n') {
            *p = 0;
            if (p == buf) {
                break;
            }
            index->lines[count++] = buf;
            buf = p + 1;
        }
    }
    index->count = count;
}
