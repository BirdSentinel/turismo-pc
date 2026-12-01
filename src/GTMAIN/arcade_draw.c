extern int g_gtmain_ot_cur_prio2_hud;
extern short g_gtmain_finish_phase;
extern int g_gtmain_finish_phase_timer;
extern int g_gtmain_active_stage_phase;
void draw_race_standings();
void draw_lap_time_banner();
void draw_caption();
void draw_race_times();
int draw_race_hud();
void draw_championship_start_caption();
#ifdef VERSION_EU
void draw_result_banner_eu();
#else
void draw_result_banner();
#endif
void draw_choice_footer_bar();

int arcade_draw(void)
{
    short mode = g_gtmain_finish_phase;
    int ot = g_gtmain_ot_cur_prio2_hud;
    int result;
    switch (mode) {
    case 7:
        draw_caption(ot, 0x44, 0x808080, 1);
        result = 0;
        break;
    case 6:
        draw_caption(ot, 0x44, 0x808080, 1);
        result = 0;
        break;
    default:
        result = 0;
        break;
    case 8:
    case 9:
        draw_race_standings(ot, 0x44, (*(unsigned short *)&g_gtmain_finish_phase_timer << 16) >> 19);
#ifdef VERSION_EU
        draw_result_banner_eu(ot, 0xf, 0x70);
#else
        draw_result_banner(ot, 0xf, 0x70);
#endif
        draw_choice_footer_bar(ot);
        result = 1;
        break;
    }
    if (result == 0) {
        draw_championship_start_caption(ot, 0x44, *(unsigned char *)&g_gtmain_active_stage_phase, 0);
        draw_race_times(ot);
        draw_lap_time_banner();
        result = draw_race_hud(ot);
    }
    return result;
}
