/* The CD read driver: a state machine stepped by libcd's sync and ready
   callbacks that seeks, sets the mode and reads sectors into a callback. */
#ifndef CD_READ_ASYNC_H
#define CD_READ_ASYNC_H

/* g_gtmenu_cd_active_op: the command in flight and what follows its completion. */
enum CdReadOp {
    CD_OP_IDLE,         /* idle callbacks installed */
    CD_OP_END,          /* go idle on completion */
    CD_OP_SEEK,         /* CdlSetloc the current sector on completion */
    CD_OP_SETLOC,       /* CdlSetloc issued; CdlSetmode follows */
    CD_OP_SETMODE,      /* CdlSetmode issued; CdlReadN follows */
    CD_OP_READN,        /* CdlReadN issued */
    CD_OP_READING,      /* sectors arrive through the ready callback */
    CD_OP_PAUSE_SEEK,   /* pause, then seek again */
    CD_OP_PAUSE_END     /* pause, then go idle */
};

/* g_gtmenu_cd_pending_cmd: a request taken at the next completion. */
enum CdReadRequest {
    CD_REQ_NONE,
    CD_REQ_RESTART,     /* read again from g_gtmenu_cd_cur_sector_lba */
    CD_REQ_STOP
};

/* g_gtmenu_cd_error_state: how the last read ended. */
enum CdReadError {
    CD_ERR_NONE,
    CD_ERR_BAD_STATE,   /* g_gtmenu_cd_active_op held no CdReadOp */
    CD_ERR_DISK,        /* CdlDiskError */
    CD_ERR_POSITION,    /* a sector's header named another sector */
    CD_ERR_NO_DISC      /* shell open or the disc not ready */
};

/* The driver's state; cd_set_idle_callbacks.c defines it and gives every
   field from last_intr_status on a symbol of its own. */
struct CdDriverState {
    int (*sector_cb)(void);
    unsigned short after_sector_cb_gap;            /* 0x7fff; nothing reads it */
    unsigned char last_intr_status;
    unsigned char pending_cmd;
    unsigned char read_abort_flag;
    unsigned char error_state;
    unsigned char active_op;
    unsigned char probe_fsm_state;
    unsigned char disc_ready_state;
    unsigned int mode_param;        /* CdControl's parameter buffer; CdlSetmode reads its first byte */
    unsigned int exec_stack_top;    /* the stack top exec_overlay_image.c hands the next program */
};

extern struct CdDriverState g_gtmenu_cd_driver_state;
extern unsigned char g_gtmenu_cd_last_intr_status;
extern unsigned char g_gtmenu_cd_pending_cmd;
extern unsigned char g_gtmenu_cd_read_abort_flag;
extern unsigned char g_gtmenu_cd_error_state;
extern unsigned char g_gtmenu_cd_active_op;
extern unsigned char g_gtmenu_cd_probe_fsm_state;
extern unsigned char g_gtmenu_cd_disc_ready_state;
extern unsigned char g_gtmenu_cd_mode_param[];
extern int g_gtmenu_cd_last_status_word;
extern int g_gtmenu_cd_cur_sector_lba;

int cd_read_default_sector_cb(void);
void cd_read_start_sector(int sector);
int (*cd_read_set_sector_cb(int (*cb)(void)))(void);

#endif
