/* Finds the pads on both ports, a multitap's four or a single pad, and polls
   each one's actuator. Returns the slot bits plus bit 8 + port for a port
   with a pad and bit 10 + port for a multitap. */

#include "pad_mgr.h"

extern unsigned char g_gtend_pad_packets[][64];
int pad_poll_actuator();

int pad_scan_ports(PadMgr *mgr)
{
    int mask;
    unsigned int i;
    unsigned char *base;
    int c1;
    int c80;
    int j;
    int port;
    int slot;

    i = 0;
    mask = 0;
    base = &g_gtend_pad_packets[0][0];
    c1 = 1;
    c80 = 0x80;
    do {
        unsigned char *p;
        mgr->slots[i].state = 0;
        p = (unsigned char *)((i << 6) + (int)base);
        if (p[0] == 0) {
            mask |= c1 << (i + 8);
            slot = i << 2;
            port = i << 4;
            if ((p[1] & 0xf0) != c80) {
                mask |= pad_poll_actuator(mgr, port, slot);
            } else {
                mask |= c1 << (i + 10);
                for (j = 0; j < 4; j++, slot++, port++) {
                    mask |= pad_poll_actuator(mgr, port, slot);
                }
            }
        }
        i++;
    } while (i < 2);
    return mask;
}
