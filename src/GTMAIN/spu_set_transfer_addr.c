extern int _spu_tsa;

int spu_set_transfer_addr(int addr)
{
    _spu_tsa = (unsigned int)addr >> 3;
    return addr;
}
