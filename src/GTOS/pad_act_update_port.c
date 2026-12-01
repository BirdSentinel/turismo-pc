/* Actuators of one pad slot: reads the slot's libpad state and sends the
   levels last asked for until the pad takes them. */
#include "pad_mgr.h"
extern unsigned char k_gtos_dualshock_act_align[];
int PadGetState(int);
int PadInfoAct(int, int, int);
void PadSetAct(int, unsigned char *, int);
int PadSetActAlign(int, unsigned char *);

int pad_act_update_port(PadMgr *mgr, int port, int idx)
{
    int bit = 1 << idx;
    ActSlot *slot = &mgr->slots[idx];
    int state;
    int act_cnt;

    /* PadGetState: 0 PadStateDiscon, 2 PadStateFindCTP1, 6 PadStateStable */
    state = (slot->state = PadGetState(port));
    act_cnt = slot->act_cnt;
    switch (state) {
    case 0:
        bit = 0;
        act_cnt = 0;
        break;
    case 2:
        act_cnt = 1;
        break;
    case 6:
        act_cnt = PadInfoAct(port, -1, 0);
        break;
    }
    slot->act_cnt = act_cnt;
    if (slot->dirty != 0) {
        int first = slot->v0;
        int second = slot->v1;
        if (act_cnt == 1) {
            if (first == 0) {
                first = (second >= 97);
            }
            second = first;
            first = 64;
        }
        slot->buf[0] = first;
        slot->buf[1] = second;
        PadSetAct(port, slot->buf, 2);
        switch (state) {
        case 0:
        case 2:
            slot->dirty = 0;
            break;
        case 6:
            if (PadSetActAlign(port, k_gtos_dualshock_act_align) != 0) {
                slot->dirty = 0;
            }
            break;
        }
    }
    return bit;
}
