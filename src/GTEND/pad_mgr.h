#ifndef PAD_MGR_H
#define PAD_MGR_H

/* One pad slot's state and its actuator (vibration) settings. */
typedef struct {
    unsigned char state;        /* PadGetState() */
    unsigned char act_cnt;
    unsigned char dirty;        /* actuator values waiting to be sent */
    unsigned char v0;
    unsigned char v1;
    unsigned char buf[2];
    unsigned char pad;
} ActSlot;

/* The pads seen on both ports, four slots per port for a multitap. */
typedef struct {
    int connected;              /* slot bits; bits 8-9 port, 10-11 multitap */
    int changed;
    unsigned char id[8];        /* each slot's received type byte */
    ActSlot slots[8];
    unsigned char type_count[16];   /* slots connected, by type */
} PadMgr;

#endif
