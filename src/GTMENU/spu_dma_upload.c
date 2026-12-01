/* Copy a block of main memory into sound RAM by DMA and wait for it to finish. */
extern long SpuIsTransferCompleted();
extern unsigned long SpuWrite();

int spu_set_transfer_addr(int addr);
void spu_set_transfer_mode(int mode);

void spu_dma_upload(int addr, unsigned char *data, unsigned long size)
{
    if (size != 0) {
        spu_set_transfer_addr(addr);
        spu_set_transfer_mode(0);
        SpuWrite(data, size);
        SpuIsTransferCompleted(1);
    }
}
