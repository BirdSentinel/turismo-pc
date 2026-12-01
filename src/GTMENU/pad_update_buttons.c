/* Updates a pad's buttons from the buffer the pad was read into: edges, then auto-repeat.
   A neGcon's analog I, II and L count as pressed at 0x68 and over. */
#include "player_pad.h"

void pad_clear_edges();
void pad_update_edges(void *, unsigned short);
int pad_repeat_tick(void *, unsigned short);

void pad_update_buttons(PadState *pad, unsigned char *buf)
{
    PadState *p = pad;
#if defined(VERSION_US) || defined(VERSION_EU)
    int btn;
    int mask;
    int i;

    if (buf == 0 || buf[0] != 0) {
        goto disconnected;
    }
    {
        int raw = ~*(unsigned short *)(buf + 2);
        int type = buf[1] & 0xf0;
        btn = raw;
        switch (type) {
        case PAD_TYPE_MOUSE:
        case PAD_TYPE_JUSTIFIER:
        case PAD_TYPE_GUNCON:
        disconnected:
            pad_clear_edges(pad);
            btn = 0;
            goto update_repeat;
        case PAD_TYPE_NEGCON:
            {
                int a = buf[5];
                int b = buf[6];
                int c = buf[7];
                if (a >= 0x68) {
                    btn |= 0x4000;
                }
                if (b >= 0x68) {
                    btn |= 0x8000;
                }
                if (c >= 0x68) {
                    btn |= 0x0400;
                }
            }
            break;
        }
    }
    pad_update_edges(pad, btn);
update_repeat:
#else
    register int btn __asm__("$19");
    register int mask __asm__("$18");
    int i;

    if (buf == 0 || buf[0] != 0) {
        pad_clear_edges(pad);
        btn = 0;
    } else {
        register unsigned int h __asm__("$2") = *(unsigned short *)(buf + 2);
        register int raw __asm__("$6") = ~h;
        btn = raw;
        if ((buf[1] & 0xf0) == PAD_TYPE_NEGCON) {
            int a = buf[5];
            int b = buf[6];
            int c = buf[7];
            if (a >= 0x68) {
                btn = raw | 0x4000;
            }
            if (b >= 0x68) {
                btn |= 0x8000;
            }
            if (c >= 0x68) {
                btn |= 0x0400;
            }
        }
        pad_update_edges(pad, btn);
    }
#endif
    mask = 0;
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        mask |= bit & pad_repeat_tick(&p->key_repeat[i], btn & bit);
    }
    p->rep = mask;
}
