/* MDEC slice decoder, run when DecDCTout ends: loads the decoded slice to VRAM and
   decodes the next one, or marks the decoder idle and calls back after the last. */
#include <sys/types.h>
#include <libpress.h>
#include "mdec_slice.h"

extern char *g_gtend_movie_slice_buf;
int LoadImage();
int movie_ring_read_sector();

void mdec_slice_next(MdecSlice *m, int *stream)
{
    register int left __asm__("$16") = m->slices_left - 1;
    {
        register char *base __asm__("$2") = g_gtend_movie_slice_buf;
        register int off __asm__("$5") = left * 0x1400;
        LoadImage(m, (char *)(off + (int)base));
    }
    m->slices_left = left;
    m->x += m->w;
    {
        register int flags __asm__("$3") = *stream;
        if (flags & 8) {
            flags &= ~8;
            *stream = flags;
            movie_ring_read_sector(stream);
        }
    }
    if (left == 0) {
        m->state = 1;
        if (m->callback != 0) {
            m->callback();
        }
    } else if (m->state != 0) {
        m->state = 1;
    } else {
        register int next __asm__("$2") = left - 1;
        register int next_off __asm__("$4");
        register char *next_base __asm__("$2");
        __asm__("" : "=r"(next) : "0"(next));
        next_off = next * 0x1400;
        next_base = g_gtend_movie_slice_buf;
        DecDCTout((u_long *)(next_off + (int)next_base), m->slice_words);
    }
}
