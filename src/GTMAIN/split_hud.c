#if defined(VERSION_US)
#define k_gtmain_split_hud_p2_pos_rect k_gtmain_us_split_hud_p2_pos_rect
#define k_gtmain_split_hud_p1_pos_rect k_gtmain_us_split_hud_p1_pos_rect
#define g_gtmain_ot_cur_prio2_hud g_gtmain_us_ot_cur_prio2_hud
#elif defined(VERSION_EU)
#define k_gtmain_split_hud_p2_pos_rect g_gtmain_eu_split_p1_pos_rect
#define k_gtmain_split_hud_p1_pos_rect g_gtmain_eu_split_p2_pos_rect
#define g_gtmain_ot_cur_prio2_hud g_gtmain_eu_ot_cur_prio2_hud
#endif

extern short k_gtmain_split_hud_p2_pos_rect[];
extern short k_gtmain_split_hud_p1_pos_rect[];
extern int g_gtmain_ot_cur_prio2_hud;
void draw_meter();
void draw_wheel_icon();
void draw_race_status_banner();
void draw_race_position();
void draw_lap_counter();

#ifdef VERSION_EU
#define OFF_STEP 4
#define X_BASE 8
#define OFF2_Y 38
#else
#define OFF_STEP 12
#define X_BASE 16
#define OFF2_Y 30
#endif

void draw_split_hud(int player, int car)
{
    int ot;
    int off;
    int bottom_y_offset;
    int message_y;

    off = player ? 0 : OFF_STEP;
    ot = g_gtmain_ot_cur_prio2_hud + 4;
    bottom_y_offset = off ^ OFF_STEP;
    message_y = 8;
    if (player) {
        message_y = 20;
    }
    draw_race_status_banner(ot, message_y, car);
    draw_lap_counter(ot, 16, X_BASE - off, car);
    draw_race_position(ot, 64, X_BASE - off, player ? k_gtmain_split_hud_p2_pos_rect : k_gtmain_split_hud_p1_pos_rect, car);
    draw_meter(ot, 0xee, bottom_y_offset + OFF2_Y, car);
    draw_wheel_icon(ot, 16, bottom_y_offset + 72, car);
}
