/* Finds the first connected pad that is a digital pad or a neGcon. */
#include "player_pad.h"

extern unsigned int g_boot_pad_mgr_state;
unsigned char *pad_get_packet();

int active_pad_find(void)
{
    unsigned int mask = g_boot_pad_mgr_state;
    unsigned int port;

    for (port = 0; port < 8; port++) {
        if (mask & (1 << port)) {
            unsigned char *packet = pad_get_packet(port);
            register unsigned int id __asm__("$3") = packet[1];
            register unsigned int type __asm__("$2") = id & 0xf0;
            if (type == PAD_TYPE_NEGCON || type == PAD_TYPE_DIGITAL) {
                return port;
            }
        }
    }
    return -1;
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_frame_vblank_count, 4\n"
    "\t.comm\tg_boot_frame_loop, 4\n"
);
