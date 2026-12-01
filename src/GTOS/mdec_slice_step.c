#include "mdec_slice.h"

int LoadImage();
int movie_ring_push_sector();
int DrawSync();
void DecDCTout();

void mdec_slice_step(MdecSlice *a0, int *a1)
{
    int cnt = a0->slices_left;
    unsigned char is24 = a0->is24;
    int flg;

    LoadImage(a0, a0->slice_buf[cnt & 1]);
    cnt--;
    a0->slices_left = cnt;
    a0->x += a0->w;
    flg = *a1;
    if (flg & 8) {
        flg &= ~8;
        *a1 = flg;
        movie_ring_push_sector(a1);
    }
    if (cnt == 0) {
        a0->state = 1;
        if (a0->callback != 0) {
            a0->callback();
        }
    } else if (a0->state != 0) {
        a0->state = 1;
    } else {
        if (is24 == 0) {
            DrawSync(0);
        }
        DecDCTout(a0->slice_buf[cnt & 1], a0->slice_words);
    }
}
