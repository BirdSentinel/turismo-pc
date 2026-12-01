extern void *g_gtmain_ot_cur_prio2_hud;
extern short g_gtmain_finish_phase;
extern char g_gtmain_car_slots[];
extern int g_gtmain_active_stage_phase;
extern unsigned char g_gtmain_active_series_or_license_class;
void championship_result_draw();
void draw_wheel_icon();
void draw_lap_time_banner();
void draw_caption();
void draw_race_times();
void draw_race_hud();
void draw_championship_start_caption();

void championship_draw(void)
{
    int shown;
    void *ot;
    unsigned char stage;
    int event;

    ot = g_gtmain_ot_cur_prio2_hud;
    switch ((short)(g_gtmain_finish_phase - 6)) {
    case 0: case 3:
        draw_caption(ot, 0x44, 0x808080, 1);
        shown = 0;
        break;
    case 1: case 2:
        championship_result_draw(ot, 0, 1);
        shown = 1;
        break;
    case 4:
        championship_result_draw(ot, 0, 0);
        shown = 1;
        break;
    case 5:
        championship_result_draw(ot, 1, 0);
        shown = 1;
        break;
    case 6:
        championship_result_draw(ot, 2, 0);
        shown = 1;
        break;
    case 7:
        championship_result_draw(ot, 2, 1);
        shown = 1;
        break;
    default:
        shown = 0;
        break;
    }
    if (shown == 0) {
        stage = *(unsigned char *)&g_gtmain_active_stage_phase;
        draw_championship_start_caption(ot, 0x44, stage, (stage ^ 2) == 0);
        draw_race_times(ot);
        draw_lap_time_banner();
        draw_race_hud(ot);
        event = g_gtmain_active_series_or_license_class;
        if (event < 22) {
            if (event >= 19)
                draw_wheel_icon(ot, 0xd8, 0xc0, g_gtmain_car_slots);
        }
    }
}
