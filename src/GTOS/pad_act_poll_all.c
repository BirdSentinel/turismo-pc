/* Actuator poll: every slot behind both ports, a multitap's four positions included. */
#include "pad_mgr.h"
#include "player_pad.h"

extern unsigned char g_gtos_pad_latched_bufs[][64];
int pad_act_update_port(PadMgr *mgr, int port, int idx);

int pad_act_poll_all(PadMgr *mgr)
{
    unsigned int port;
    int present;
    int bufs;                   /* kept: as a pointer, the sum puts the base first in the addu */
    int one;
    int multitap;
    unsigned char *buf;
    int idx;
    int port_id;
    int tap;

    port = 0;
    present = 0;
    bufs = (int)g_gtos_pad_latched_bufs;
    one = 1;
    multitap = PAD_TYPE_MULTITAP;
    do {
        mgr->slots[port].state = 0;
        buf = (unsigned char *)((port << 6) + bufs);
        if (buf[0] == 0) {
            present |= one << (port + 8);
            idx = port << 2;
            port_id = port << 4;
            if ((buf[1] & 0xf0) != multitap) {
                present |= pad_act_update_port(mgr, port_id, idx);
            } else {
                present |= one << (port + 10);
                tap = 0;
                do {
                    present |= pad_act_update_port(mgr, port_id, idx);
                    tap++;
                    idx++;
                    port_id++;
                } while (tap < 4);
            }
        }
        port++;
    } while (port < 2);
    return present;
}
