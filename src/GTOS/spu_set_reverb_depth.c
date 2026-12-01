typedef unsigned short U16;
struct SpuRegs {
    U16 pad[0xc2];
    U16 rvol_l;
    U16 rvol_r;
};

void spu_set_reverb_depth(int l, int r)
{
    volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
    spu->rvol_l = l;
    spu->rvol_r = r;
}
