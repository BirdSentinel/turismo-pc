/* Pad polling: latches the pads' receive buffers, polls every slot and counts the pad types present. */
#include "pad_mgr.h"

extern char g_gtos_pad_mgr_state[];
extern char g_gtos_pad_dma_bufs[];
extern char g_gtos_pad_latched_bufs[];
unsigned char *pad_raw_buffer();
int pad_act_poll_all();
int crt_memset();
int crt_memcpy();

int gtos_pad_update(void)
{
    PadMgr *mgr;
    int present;
    int previous;
    int changed;
    int slot;
    int one;
    unsigned char type;

    crt_memcpy(g_gtos_pad_latched_bufs, g_gtos_pad_dma_bufs, 0x80);
    mgr = (PadMgr *)g_gtos_pad_mgr_state;
    crt_memset(mgr->type_count, 0, sizeof(mgr->type_count));
    present = pad_act_poll_all(mgr);
    slot = 0;
    one = 1;
    previous = mgr->present;
    mgr->present = present;
    changed = previous ^ present;
    mgr->changed = changed;
    do {
        type = 0;
        /* kept: with a literal 1, combine rewrites the test as (present >> slot) & 1 */
        if ((one << slot) & present) {
            type = pad_raw_buffer(slot)[1];
            mgr->type_count[type >> 4]++;
        }
        mgr->type[slot] = type;
        slot++;
    } while (slot < 8);
    return changed;
}
