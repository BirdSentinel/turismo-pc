/* The Western prize screen: the race's placing, the credits before and
 * gained, the new total and the prompt, each sliding in on its own frame. */
#if defined(VERSION_US) || defined(VERSION_EU)
extern char *g_gtmain_west_prize_rank_ptrs[];
extern char k_gtmain_west_credit_color_ids[];
extern char k_gtmain_west_podium_color_table[][4];
extern char g_gtmain_us_menu_work_area[];
extern char g_gtmain_str_press_any_button[];
extern char g_gtmain_str_total_credits[];
extern char g_gtmain_str_pole_position[];
void draw_text_slide_in();
void draw_credit_amount();
int menu_pulse_color();
void font_set_face();
void font_set_mode();
void font_set_tint();
int font_string_width();
int font_print_string();

struct ResultState {
    unsigned char flags;
    char after_flags_padding;
    signed char mode;
    char after_mode_padding;
    int before;
    int after;
    int gain;
    short before_width;
    short width;
    int rate;
    short frames;
    char before_phase_padding[44];
    short phase;
    unsigned char lang;
};

int prize_result_draw_west(int ot, int x, int y, int unused, int brightness)
{
    struct ResultState *r;
    int mode;
    int lang;
    int credit_color;
    int place_color;
    int t;
    char *s;
    int w;
    int cx;

    font_set_mode(0);
    r = (struct ResultState *)g_gtmain_us_menu_work_area;
    mode = r->mode;
    lang = r->lang;
    credit_color = k_gtmain_west_credit_color_ids[lang];
    place_color = 3;
    if (mode < 3) {
        if (mode >= 0) {
            place_color = k_gtmain_west_podium_color_table[mode][lang];
        }
    }
    t = r->phase - 66;
    if (t >= 0) {
        draw_credit_amount(ot, x, y, credit_color, brightness, r->before, r->before_width, 92, t);
    }
    t = r->phase - 90;
    if (t >= 0) {
        draw_credit_amount(ot, x, y, credit_color, brightness, r->after - r->before, r->width, 158, t);
    }
    t = r->phase - 54;
    if (t >= 0) {
        s = g_gtmain_west_prize_rank_ptrs[r->mode];
        if ((*(int *)r & 0xffff00) == 0) {
            s = g_gtmain_str_pole_position;
        }
        cx = 160;
        w = font_string_width(3, s);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 64, s, place_color, brightness, t);
    }
    font_set_face(2);
    t = r->phase - 78;
    if (t >= 0) {
        s = g_gtmain_str_total_credits;
        cx = 160;
        w = font_string_width(2, s);
        draw_text_slide_in(ot, x - ((w >> 1) - cx), y + 136, s, 3, brightness, t);
    }
    if (r->phase >= 170) {
        font_set_tint(menu_pulse_color(brightness >> 1));
        cx = 160;
        w = font_string_width(2, g_gtmain_str_press_any_button);
        font_print_string(ot, x - ((w >> 1) - cx), y + 204, g_gtmain_str_press_any_button);
    }
    return 0;
}
#endif
