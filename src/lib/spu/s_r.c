/*
 * Read data from SPU sound RAM into main memory (SpuRead).
 */
#include <stddef.h>
#include <sys/types.h>
#include <libspu.h>

#include "spu_int.h"

extern unsigned long _spu_Fr(unsigned char *addr, unsigned long size);

unsigned long SpuRead(unsigned char *addr, unsigned long size)
{
    if (size > SPU_MAX_TRANSFER_SIZE) {
        size = SPU_MAX_TRANSFER_SIZE;
    }
    _spu_Fr(addr, size);
    if (_spu_transferCallback == NULL) {
        _spu_inTransfer = 0;
    }
    return size;
}
