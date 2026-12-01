/* Pad: turns a pad's answer into its buttons, edges and auto-repeat for the frame. */
#include "player_pad.h"

/* A pad's answer as libpad receives it. */
typedef struct PadPacket {
    unsigned char status;       /* 0: a pad answered */
    unsigned char type;         /* PAD_TYPE_* in the high nibble */
    unsigned short buttons;     /* one bit per button, 0 while pressed */
    unsigned char analog[4];    /* neGcon: twist, I, II, L */
} PadPacket;

void pad_buttons_clear();
void pad_buttons_update(PadState *pad, unsigned short buttons);
int pad_repeat_step(KeyRepeat *, unsigned short);

void pad_decode_packet(PadState *pad, PadPacket *packet)
{
    PadState *p = pad;
#if defined(VERSION_US) || defined(VERSION_EU)
    int btn;
    int mask;
    int i;

    if (packet == 0 || packet->status != 0) {
        goto disconnected;
    }
    {
        int raw = ~packet->buttons;
        int type = packet->type & 0xf0;
        btn = raw;
        switch (type) {
        case PAD_TYPE_MOUSE:
        case PAD_TYPE_JUSTIFIER:
        case PAD_TYPE_GUNCON:
        disconnected:
            pad_buttons_clear(pad);
            btn = 0;
            goto update_repeat;
        case PAD_TYPE_NEGCON:
            {
                int a = packet->analog[1];
                int b = packet->analog[2];
                int c = packet->analog[3];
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
    pad_buttons_update(pad, btn);
update_repeat:
#else
    register int btn __asm__("$19");
    register int mask __asm__("$18");
    int i;

    if (packet == 0 || packet->status != 0) {
        pad_buttons_clear(pad);
        btn = 0;
    } else {
        register unsigned int h __asm__("$2") = packet->buttons;
        register int raw __asm__("$6") = ~h;
        btn = raw;
        if ((packet->type & 0xf0) == PAD_TYPE_NEGCON) {
            int a = packet->analog[1];
            int b = packet->analog[2];
            int c = packet->analog[3];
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
        pad_buttons_update(pad, btn);
    }
#endif
    mask = 0;
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        mask |= bit & pad_repeat_step(&p->key_repeat[i], btn & bit);
    }
    p->rep = mask;
}
