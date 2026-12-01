/* Unpacks a "@(#)GT-ZIP" image into dst, or into a new heap allocation when dst is null. */
#include "gtzip.h"

void *lz_decompress(void *, unsigned char *, int);
void *heap_alloc();

void *lz_decompress_block(void *dst, GtZip *zip)
{
    int size = zip->size;

    if (dst == 0) {
        dst = heap_alloc(size);
        if (dst == 0) {
            return 0;
        }
    }
    return lz_decompress(dst, zip->data, size);
}
