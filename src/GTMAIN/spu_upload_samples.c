#include "sound_driver.h"

extern long SpuIsTransferCompleted();
extern unsigned long SpuWrite();
int spu_set_transfer_addr(int arg0);
void spu_set_transfer_mode(int mode);
void spu_upload_samples(int spu_addr, unsigned char *data, unsigned long size)
{
    if (size != 0) {
        spu_set_transfer_addr(spu_addr);
        spu_set_transfer_mode(0);
        SpuWrite(data, size);
        SpuIsTransferCompleted(1);
    }
}
