/*
 * Write data from main memory to SPU sound RAM (SpuWrite).
 */
#include <stddef.h>
#include <sys/types.h>
#include <libspu.h>

#include "spu_int.h"

#if SDK_RELEASE >= 410
extern unsigned long _spu_Fw(unsigned char *addr, unsigned long size);
#endif

unsigned long SpuWrite(unsigned char *addr, unsigned long size)
{
    if (size > SPU_MAX_TRANSFER_SIZE) {
        size = SPU_MAX_TRANSFER_SIZE;
    }
#if SDK_RELEASE >= 410
    _spu_Fw(addr, size);
#else
    _spu_write(addr, size);
#endif
    if (_spu_transferCallback == NULL) {
        _spu_inTransfer = 0;
    }
    return size;
}
