/* Forgets the active pad: clears its state and its port. */
#include "player_pad.h"

int g_boot_active_pad_port = -1;    /* port active_pad_find last found; -1: none */
extern PadState g_boot_pad_input_state;
void pad_state_reset();

static void active_pad_reset(void)
{
    pad_state_reset(&g_boot_pad_input_state);
    g_boot_active_pad_port = -1;
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_cd_load_state_state, 4\n"
    "\t.comm\tg_boot_frame_vblank_cb, 4\n"
);
