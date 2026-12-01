/* Reads a pad's buttons from its received packet into its PadState: edges and
 * auto-repeat, with a NeGcon's analog I, II and L counted as cross, square and L1. */
#include "player_pad.h"

void pad_buttons_clear();
void pad_buttons_update(void *, unsigned short);
int key_repeat_step(void *, unsigned short);

void player_pad_update_gtmain(PadState *pad, unsigned char *buf)
{
    PadState *state = pad;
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
            pad_buttons_clear(pad);
            btn = 0;
            goto update_repeat;
        case PAD_TYPE_NEGCON:
            {
                int button_i = buf[5];
                int button_ii = buf[6];
                int button_l = buf[7];
                if (button_i >= 0x68) {
                    btn |= 0x4000;
                }
                if (button_ii >= 0x68) {
                    btn |= 0x8000;
                }
                if (button_l >= 0x68) {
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

    if (buf == 0 || buf[0] != 0) {
        pad_buttons_clear(pad);
        btn = 0;
    } else {
        register unsigned int bits __asm__("$2") = *(unsigned short *)(buf + 2);
        register int raw __asm__("$6") = ~bits;
        btn = raw;
        if ((buf[1] & 0xf0) == PAD_TYPE_NEGCON) {
            int button_i = buf[5];
            int button_ii = buf[6];
            int button_l = buf[7];
            if (button_i >= 0x68) {
                btn = raw | 0x4000;
            }
            if (button_ii >= 0x68) {
                btn |= 0x8000;
            }
            if (button_l >= 0x68) {
                btn |= 0x0400;
            }
        }
        pad_buttons_update(pad, btn);
    }
#endif
    mask = 0;
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        mask |= bit & key_repeat_step(&state->key_repeat[i], btn & bit);
    }
    state->rep = mask;
}
