extern signed char g_gtmain_replay_blink_counter;
extern char g_gtmain_replay_label[];
extern int replay_mode;
extern int g_gtmain_ot_cur_prio2_hud;
int font_draw_mono_string();
int font_set_face();
int font_set_tint();

void draw_replay_label(void)
{
    if (replay_mode == 1 && g_gtmain_replay_blink_counter >= 0) {
        font_set_face(1);
        font_set_tint(0x808080);
        font_draw_mono_string(g_gtmain_ot_cur_prio2_hud, 0xc, 0xd8, g_gtmain_replay_label);
    }
}
