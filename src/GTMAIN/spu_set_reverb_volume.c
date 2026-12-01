#include "sound_driver.h"

typedef unsigned short U16;
struct SpuRegs {
    U16 pad[0xc2];
    U16 rvol_l;
    U16 rvol_r;
};

void spu_set_reverb_volume(int left, int right)
{
    volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
    spu->rvol_l = left;
    spu->rvol_r = right;
}
