/* Replay start captions: the course caption and the blinking replay label while the countdown runs. */
#include "race_font.h"
#include "race_labels.h"

extern struct RaceResultLabel g_gtmain_caption_replay_entry[];
extern signed char g_gtmain_replay_blink_counter;
extern int replay_mode;
extern short start_countdown_frames;
extern int g_gtmain_ot_cur_prio2_hud;
int font_set_face();
int font_set_tint();
int font_print_string();

void draw_replay_start_captions(void)
{
    int ot;

    if (start_countdown_frames != 0 && replay_mode == 1) {
        ot = g_gtmain_ot_cur_prio2_hud;
        font_set_face(RACE_FONT_24);
        font_set_tint(0x808080);
        font_print_string(ot, g_gtmain_caption_replay_entry[4].x, 0x44, g_gtmain_caption_replay_entry[4].text);
        if (g_gtmain_replay_blink_counter >= 0) {
            font_print_string(ot, g_gtmain_caption_replay_entry[0].x, 0x60, g_gtmain_caption_replay_entry[0].text);
        }
    }
}
