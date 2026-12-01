/* Unpacks a "@(#)GT-ZIP" image, into dst or a new allocation when dst is null. */

#include "gtzip.h"

void *gtzip_decompress(void *, unsigned char *, int);
void *heap_alloc();

void *gtzip_unpack(void *dst, GtZip *zip)
{
    int size = zip->size;

    if (dst == 0) {
        dst = heap_alloc(size);
        if (dst == 0) {
            return 0;
        }
    }
    return gtzip_decompress(dst, zip->data, size);
}
