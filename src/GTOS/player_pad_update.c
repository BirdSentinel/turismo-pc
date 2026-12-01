/* A pad's buttons for the frame from its receive buffer: held buttons, edges and
   auto-repeat; a NeGcon's analog I, II and L press buttons from 0x68 on. */
#include "player_pad.h"

void pad_btn_clear();
void pad_btn_update(void *, unsigned short);
int pad_repeat_step(void *, unsigned short);

void player_pad_update(PadState *pad, unsigned char *buf)
{
    PadState *p = pad;  /* kept: the plain form compiles differently; cause not established */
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
            pad_btn_clear(pad);
            btn = 0;
            goto update_repeat;
        case PAD_TYPE_NEGCON:
            {
                int analog_i = buf[5];
                int analog_ii = buf[6];
                int analog_l = buf[7];
                if (analog_i >= 0x68) {
                    btn |= 0x4000;
                }
                if (analog_ii >= 0x68) {
                    btn |= 0x8000;
                }
                if (analog_l >= 0x68) {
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

    if (buf == 0 || buf[0] != 0) {
        pad_btn_clear(pad);
        btn = 0;
    } else {
        register unsigned int h __asm__("$2") = *(unsigned short *)(buf + 2);
        register int raw __asm__("$6") = ~h;
        btn = raw;
        if ((buf[1] & 0xf0) == PAD_TYPE_NEGCON) {
            int analog_i = buf[5];
            int analog_ii = buf[6];
            int analog_l = buf[7];
            if (analog_i >= 0x68) {
                btn = raw | 0x4000;
            }
            if (analog_ii >= 0x68) {
                btn |= 0x8000;
            }
            if (analog_l >= 0x68) {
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
