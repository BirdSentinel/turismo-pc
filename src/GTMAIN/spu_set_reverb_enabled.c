#include "sound_driver.h"

typedef unsigned short U16;
struct SpuRegs {
    U16 pad[0xd5];
    U16 cnt;
};

void spu_set_reverb_enabled(int on)
{
    volatile struct SpuRegs *spu = (volatile struct SpuRegs *)0x1f801c00;
    unsigned int v = spu->cnt;
    v &= 0xff7f;
    v |= (on & 1) << 7;
    spu->cnt = v;
}
