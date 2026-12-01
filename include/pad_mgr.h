#ifndef PAD_MGR_H
#define PAD_MGR_H

/* Slot n is port n / 4, multitap position n % 4. */

/* One slot's actuator state, as pad_act_update_port keeps it. */
typedef struct {
    unsigned char state;
    unsigned char act_cnt;
    unsigned char dirty;
    unsigned char v0;
    unsigned char v1;
    unsigned char buf[2];
    unsigned char pad;
} ActSlot;

typedef struct {
    int present;                    /* bit n: slot n has a pad; 8 + port: the port answered; 10 + port: a multitap */
    int changed;                    /* present bits that changed at the last poll */
    unsigned char type[8];          /* each slot's received type byte, 0 when empty */
    ActSlot slots[8];
    unsigned char type_count[16];   /* slots holding each pad type (the type byte's high nibble) */
} PadMgr;

#endif
