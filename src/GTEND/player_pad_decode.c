/* Reads a pad's received packet into its button state: buttons held, their
   edges and auto-repeat. A neGcon (type 0x20) also presses Cross, Square and
   L1 when its I, II and L are pressed past 0x68. */

#include "player_pad.h"

void pad_btn_clear();
void pad_btn_update(void *, unsigned short);
int pad_repeat_step(void *, unsigned short);

void player_pad_decode(PadState *pad, unsigned char *packet)
{
    PadState *p = pad;
#if defined(VERSION_US) || defined(VERSION_EU)
    int btn;
    int mask;
    int i;

    if (packet == 0 || packet[0] != 0) {
        goto disconnected;
    }
    {
        int raw = ~*(unsigned short *)(packet + 2);
        int type = packet[1] & 0xf0;
        btn = raw;
        switch (type) {
        case 0x10:
        case 0x30:
        case 0x60:
        disconnected:
            pad_btn_clear(pad);
            btn = 0;
            goto update_repeat;
        case 0x20:
            {
                int a = packet[5];
                int b = packet[6];
                int c = packet[7];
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
    pad_btn_update(pad, btn);
update_repeat:
#else
    register int btn __asm__("$19");
    register int mask __asm__("$18");
    int i;

    if (packet == 0 || packet[0] != 0) {
        pad_btn_clear(pad);
        btn = 0;
    } else {
        register unsigned int h __asm__("$2") = *(unsigned short *)(packet + 2);
        register int raw __asm__("$6") = ~h;
        btn = raw;
        if ((packet[1] & 0xf0) == 0x20) {
            int a = packet[5];
            int b = packet[6];
            int c = packet[7];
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
        pad_btn_update(pad, btn);
    }
#endif
    mask = 0;
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        mask |= bit & pad_repeat_step(&p->key_repeat[i], btn & bit);
    }
    p->rep = mask;
}
