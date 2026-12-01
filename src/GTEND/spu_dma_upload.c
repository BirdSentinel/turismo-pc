/* Copies size bytes from data to SPU sound memory at addr by DMA and waits for
   the transfer; does nothing for an empty block. */

extern long SpuIsTransferCompleted();
extern unsigned long SpuWrite();
int spu_set_transfer_addr();
void spu_set_transfer_mode();

void spu_dma_upload(int addr, int data, int size)
{
    if (size != 0) {
        spu_set_transfer_addr(addr);
        spu_set_transfer_mode(0);
        SpuWrite(data, size);
        SpuIsTransferCompleted(1);
    }
}
