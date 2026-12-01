#ifdef VERSION_EU
/* Blinking replay label in the lower left corner during a replay. */
#include "race_font.h"

extern signed char g_gtmain_replay_blink_counter;
extern int replay_mode;
extern int g_gtmain_ot_cur_prio2_hud;
extern char g_gtmain_eu_str_hud_replay[];
int font_set_face();
int font_set_tint();
int font_print_string();

void draw_replay_label_eu(void)
{
    int blink;

    if (replay_mode == 1) {
        blink = g_gtmain_replay_blink_counter;
        if (blink >= 0) {
            font_set_face(RACE_FONT_8);
            font_set_tint(0x808080);
            font_print_string(g_gtmain_ot_cur_prio2_hud, 0x10, 0xe4, (int)g_gtmain_eu_str_hud_replay);
        }
    }
}
#endif
