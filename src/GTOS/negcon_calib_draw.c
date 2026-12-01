extern char k_gtos_jp_ctrl_steer_max_prompt[];
extern char k_gtos_jp_ctrl_steer_opp_max_prompt[];
extern char g_gtos_analog_calib_axis_mode;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtos_loc_strings_buf[];
char *k_gtos_analog_calib_help_table[8] = {
    g_gtos_loc_strings_buf + 0x2127, g_gtos_loc_strings_buf + 0x2178, g_gtos_loc_strings_buf + 0x214b, g_gtos_loc_strings_buf + 0x21d4,
    g_gtos_loc_strings_buf + 0x21a7, g_gtos_loc_strings_buf + 0x222b, g_gtos_loc_strings_buf + 0x2204, g_gtos_loc_strings_buf + 0x225d,
};
#else
extern char k_gtos_jp_calib_steer_center_help[];
extern char k_gtos_jp_calib_steer_lock_help[];
extern char k_gtos_jp_calib_steer_margin_help[];
extern char k_gtos_jp_calib_accel_lock_help[];
extern char k_gtos_jp_calib_accel_margin_help[];
extern char k_gtos_jp_calib_brake_lock_help[];
extern char k_gtos_jp_calib_brake_margin_help[];
extern char k_gtos_jp_calib_exit_help[];
char *k_gtos_analog_calib_help_table[8] = {
    (void *)&k_gtos_jp_calib_steer_center_help, (void *)&k_gtos_jp_calib_steer_lock_help, (void *)&k_gtos_jp_calib_steer_margin_help, (void *)&k_gtos_jp_calib_accel_lock_help,
    (void *)&k_gtos_jp_calib_accel_margin_help, (void *)&k_gtos_jp_calib_brake_lock_help, (void *)&k_gtos_jp_calib_brake_margin_help, (void *)&k_gtos_jp_calib_exit_help,
};
#endif
extern unsigned char *g_gtos_pad_cfg_raw_bufs[];
extern unsigned char g_gtos_pad_cfg_dev_kind[];
extern signed char g_gtos_pad_cfg_edit_focus;
extern unsigned char g_gtos_negcon_calib_lo;
extern unsigned char g_gtos_negcon_calib_hi;
extern char g_gtos_p1_car_model_buf[];

#if defined(VERSION_US)
extern char g_gtos_us_ctrl_accel_label[];
extern char g_gtos_us_ctrl_brakes_label[];
extern char g_gtos_us_ctrl_exit_label[];
extern char g_gtos_us_ctrl_push_r_hint[];
#define STR_ACCEL g_gtos_us_ctrl_accel_label
#define STR_BRAKE g_gtos_us_ctrl_brakes_label
#define STR_EXIT g_gtos_us_ctrl_exit_label
#define STR_HINT g_gtos_us_ctrl_push_r_hint
#elif defined(VERSION_EU)
extern char g_gtos_eu_ctrl_accel_label[];
extern char g_gtos_eu_ctrl_brakes_label[];
extern char g_gtos_eu_ctrl_exit_label[];
extern char g_gtos_eu_ctrl_push_r_hint[];
#define STR_ACCEL g_gtos_eu_ctrl_accel_label
#define STR_BRAKE g_gtos_eu_ctrl_brakes_label
#define STR_EXIT g_gtos_eu_ctrl_exit_label
#define STR_HINT g_gtos_eu_ctrl_push_r_hint
#else
extern char k_gtos_jp_car_stat_accel_label[];
extern char k_gtos_jp_ctrl_brake_label[];
extern char k_gtos_str_exit_jp[];
extern char k_gtos_jp_ctrl_push_r_hint[];
#define STR_ACCEL k_gtos_jp_car_stat_accel_label
#define STR_BRAKE k_gtos_jp_ctrl_brake_label
#define STR_EXIT k_gtos_str_exit_jp
#define STR_HINT k_gtos_jp_ctrl_push_r_hint
#endif

int menu_palette_color();
int pack_gray_rgb();
int menu_pulse_channel();
#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_kanji_string();
int kanji_string_width();
#endif
int draw_text_kerned();
int font_text_width_spaced();
int clamp_int();
void negcon_draw_steer_capture_gauge();
void negcon_draw_steer_gauge();
void negcon_draw_pedal_gauge();
void car_preview_draw();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();

void negcon_calib_draw(int screen, int x, int y, int brightness, int choice, unsigned char *desc, int slot, int mode)
{
    int lo = 0;
    int hi = 1;
    int lower = -1;
    int upper = -1;
    unsigned char *cfg = desc + 10;
    unsigned char *buf;
    int kind;
    int steer;
    int sel;
    int accel;
    int brake;
    int left;

    g_gtos_pad_cfg_edit_focus = mode;
    buf = g_gtos_pad_cfg_raw_bufs[slot];
    kind = g_gtos_pad_cfg_dev_kind[slot];
    switch (g_gtos_analog_calib_axis_mode) {
    case 0: {
        char *msg;
        steer = buf[4];
        negcon_draw_steer_capture_gauge(steer, 0, 255, screen, x - 128, y + 35, brightness, -1);
#if defined(VERSION_US) || defined(VERSION_EU)
        bmp_font_set_color(pack_gray_rgb(brightness >> 1));
        bmp_font_select(2);
        font_set_code(2);
        msg = k_gtos_jp_ctrl_steer_max_prompt;
        draw_text_kerned(screen, x - (font_text_width_spaced(2, msg, 0) >> 1), y + 140, msg, 0);
#else
        msg = k_gtos_jp_ctrl_steer_max_prompt;
        draw_kanji_string(screen, x - (kanji_string_width(msg) >> 1), y + 140, msg);
#endif
        return;
    }
    case 1: {
        char *msg;
        steer = buf[4];
        negcon_draw_steer_capture_gauge(steer, 0, 255, screen, x - 128, y + 35, brightness, g_gtos_negcon_calib_lo);
#if defined(VERSION_US) || defined(VERSION_EU)
        bmp_font_set_color(pack_gray_rgb(brightness >> 1));
        bmp_font_select(2);
        font_set_code(2);
        msg = k_gtos_jp_ctrl_steer_opp_max_prompt;
        draw_text_kerned(screen, x - (font_text_width_spaced(2, msg, 0) >> 1), y + 140, msg, 0);
#else
        msg = k_gtos_jp_ctrl_steer_opp_max_prompt;
        draw_kanji_string(screen, x - (kanji_string_width(msg) >> 1), y + 140, msg);
#endif
        return;
    }
    case 2:
        lower = g_gtos_negcon_calib_lo;
        upper = g_gtos_negcon_calib_hi;
        break;
    }

    sel = (g_gtos_pad_cfg_edit_focus != 0) ? choice : -1;
    if (kind == 2) {
        int axis;
        if (cfg[2] >= 16) {
            steer = buf[4];
            lo = cfg[10];
            hi = cfg[11];
        } else {
            steer = -1;
        }
        axis = cfg[3];
        if (axis >= 16) {
            accel = *(unsigned char *)((int)buf + axis - 12);
        } else {
            accel = -1;
        }
        axis = cfg[4];
        if (axis >= 16) {
            brake = *(unsigned char *)((int)buf + axis - 12);
        } else {
            brake = -1;
        }
    } else {
        steer = -1;
        accel = -1;
        brake = -1;
    }

    left = x - 128;
    negcon_draw_steer_gauge(steer, 0, 255, cfg[9], cfg[10], cfg[11], screen, left, y + 35, brightness, sel, lower, upper);
    negcon_draw_pedal_gauge(accel, 0, 255, cfg[12], cfg[13], screen, left, y + 78, brightness, sel - 3, STR_ACCEL);
    negcon_draw_pedal_gauge(brake, 0, 255, cfg[14], cfg[15], screen, left, y + 108, brightness, sel - 5, STR_BRAKE);

    if (g_gtos_pad_cfg_edit_focus != 0) {
        int col;
        char *exitStr;
        bmp_font_select(1);
        font_set_code(0);
        if (choice == 7) {
            col = menu_palette_color(6, menu_pulse_channel(0, brightness >> 1));
        } else {
            col = menu_palette_color(6, brightness >> 1);
        }
        bmp_font_set_color(col);
        exitStr = STR_EXIT;
        draw_text_kerned(screen, x - (font_text_width_spaced(1, exitStr, 0) >> 1) + 64, y + 24, exitStr, 0);
    }

    if (sel >= 0) {
        char *help;
#if defined(VERSION_US) || defined(VERSION_EU)
        bmp_font_select(1);
        bmp_font_set_color(pack_gray_rgb(brightness >> 1));
        help = k_gtos_analog_calib_help_table[sel];
        draw_text_kerned(screen, x - (font_text_width_spaced(1, help, 0) >> 1), y + 146, help, 0);
#else
        help = k_gtos_analog_calib_help_table[sel];
        draw_kanji_string(screen, x - (kanji_string_width(help) >> 1), y + 146, help);
#endif
    }

    if (g_gtos_pad_cfg_edit_focus != 0) {
        if (sel != 7) {
            char *hint;
            bmp_font_set_color(menu_palette_color(7, brightness >> 1));
            bmp_font_select(1);
            font_set_code(0);
            hint = STR_HINT;
            draw_text_kerned(screen, x - (font_text_width_spaced(1, hint, 0) >> 1), y + 8, hint, 0);
        }
        if (steer >= 0) {
            int angle = steer - cfg[9];
            if (hi == lo) {
                angle = 0x800;
            } else if (angle >= 0) {
                angle = clamp_int(angle, lo, hi) - lo;
                angle = 0x800 - ((angle << 10) / (hi - lo));
            } else {
                angle = clamp_int(-angle, lo, hi) - lo;
                angle = ((angle << 10) / (hi - lo)) + 0x800;
            }
            car_preview_draw(screen, x, y + 32, 0xe00, 0, 0, 0, 0x800 - angle, 0, 0, 0, 0x8000, 0x8000, g_gtos_p1_car_model_buf, 21, 0x4018, 29, 0x7c38, 450, 64, 64);
        }
    }
}
