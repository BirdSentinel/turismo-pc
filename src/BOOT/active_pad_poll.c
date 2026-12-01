/* Reads the active pad for the frame, resetting its state when the pad changes port;
   returns null while no pad is found. */
#include "player_pad.h"

extern int g_boot_active_pad_port;
extern PadState g_boot_pad_input_state;
int active_pad_find();
void pad_state_reset();
unsigned char *pad_get_packet();
void pad_decode_packet();

static PadState *active_pad_poll(void)
{
    PadState *pad = &g_boot_pad_input_state;
    int port = active_pad_find();
    PadState *ret;

    if (port != g_boot_active_pad_port) {
        pad_state_reset(pad);
    }
    g_boot_active_pad_port = port;
    if (port != -1) {
        pad_decode_packet(pad, pad_get_packet(port));
        ret = pad;
    } else {
        ret = 0;
    }
    return ret;
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_frame_vsync_wait, 4\n"
);
