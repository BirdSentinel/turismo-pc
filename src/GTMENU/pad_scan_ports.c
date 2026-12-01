/* Polls the pads on both ports, each slot of a multitap in turn. Returns the
 * present bits of PadMgr. */
#include "pad_mgr.h"

extern char g_gtmenu_pad_latched_buf[];
int pad_poll_actuator(PadMgr *, int, int);

int pad_scan_ports(PadMgr *mgr)
{
    unsigned int port;
    int present;
    unsigned char *latched;
    int one;
    int multitap;
    unsigned char *rx;
    int pad_port;
    int slot;
    int tap;

    port = 0;
    present = 0;
    latched = (unsigned char *)g_gtmenu_pad_latched_buf;
    /* kept: the plain literals compile differently; cause not established */
    one = 1;
    multitap = 0x80;
    do {
        mgr->slots[port].state = 0;
        rx = (unsigned char *)((port << 6) + (int)latched);
        if (rx[0] == 0) {
            present |= one << (port + 8);
            slot = port << 2;
            pad_port = port << 4;
            if ((rx[1] & 0xf0) != multitap) {
                present |= pad_poll_actuator(mgr, pad_port, slot);
            } else {
                present |= one << (port + 10);
                for (tap = 0; tap < 4; tap++, slot++, pad_port++) {
                    present |= pad_poll_actuator(mgr, pad_port, slot);
                }
            }
        }
        port++;
    } while (port < 2);
    return present;
}
