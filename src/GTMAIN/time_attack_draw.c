extern int g_gtmain_ot_cur_prio2_hud;
extern short g_gtmain_finish_phase;
extern char g_gtmain_session_settings[];
void draw_lap_time_banner();
void draw_race_gap_banner(void);
void draw_caption();
void draw_race_times();
int draw_race_hud();
void draw_race_title_countdown();

int time_attack_draw(void)
{
    int state;
    int ot;
    int title;

    state = g_gtmain_finish_phase;
    ot = g_gtmain_ot_cur_prio2_hud;
    if (state != 0) {
        draw_caption(ot, 0x44, 0x808080, 1);
    }
    if ((unsigned char)g_gtmain_session_settings[0] == 1) {
        title = 8;
    } else {
        title = 9;
    }
    draw_race_title_countdown(ot, 0x44, title);
    draw_race_times(ot);
    draw_lap_time_banner();
    draw_race_gap_banner();
    return draw_race_hud(ot);
}
