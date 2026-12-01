#include "player_pad.h"

extern unsigned char g_gtmain_active_event_kind;
extern char g_gtmain_p2_controller_port;
extern char g_gtmain_p1_controller_port;
extern KeyRepeat g_gtmain_pad_repeat_timing;
extern char g_gtmain_p1_pad_state[];
extern char g_gtmain_aux_pad_state[];
extern char g_gtmain_p2_pad_state[];
extern char g_gtmain_p1_controller_config[];
extern char g_gtmain_p2_controller_config[];
void clear_player_pad(char *);
void init_pad_config(unsigned char *);

void init_player_pads(void)
{
    g_gtmain_p2_controller_port = -1;
    g_gtmain_p1_controller_port = 0;
    if (g_gtmain_active_event_kind == 2) {
        g_gtmain_p2_controller_port = 4;
    }
    init_pad_config(g_gtmain_p1_controller_config);
    init_pad_config(g_gtmain_p2_controller_config);
    {
        unsigned char *p = &g_gtmain_pad_repeat_timing.delay;
        unsigned char *q;
        *p = 15;
        q = p + 1;
        *q = 5;
    }
    clear_player_pad(g_gtmain_p1_pad_state);
    clear_player_pad(g_gtmain_p2_pad_state);
    clear_player_pad(g_gtmain_aux_pad_state);
    *(short *)g_gtmain_aux_pad_state = -1;
    *(short *)g_gtmain_p1_pad_state = g_gtmain_p1_controller_port;
    *(short *)g_gtmain_p2_pad_state = g_gtmain_p2_controller_port;
}
