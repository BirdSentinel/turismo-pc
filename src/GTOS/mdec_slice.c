#include "mdec_slice.h"

void DecDCTReset();
void DecDCTin();
void DecDCTout();
int DrawSync();

void mdec_slice_start(MdecSlice *m, int x, int y, int rl)
{
    unsigned char is24;
    unsigned short slices;

    is24 = m->is24;
    slices = m->slices;
    m->state = 0;
    m->slices_left = slices;
    if (is24 != 0) {
        m->x = x * 3 >> 1;
    } else {
        m->x = x;
    }
    m->y = y;
    DecDCTReset(1);
    if (is24 == 0) {
        DrawSync(0);
    }
    DecDCTin(rl, is24 & 1);
    DecDCTout(m->slice_buf[slices & 1], m->slice_words);
}
