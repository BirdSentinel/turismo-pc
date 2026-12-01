extern char g_gtmain_split_screen_flag;
extern int g_gtmain_ot_cur_prio2_hud;
extern short g_gtmain_finish_phase;

void font_draw_mono_string(int, int, int, char *);
void font_set_face(int);
void font_set_tint(int);

void draw_split_time_delta(char *text)
{
    int color = 0x808080;
    int oppositeColor = 0x808080;
    int sign = *text;
    int ot = g_gtmain_ot_cur_prio2_hud;
    int oppositeSign = sign;

    switch (sign) {
    case '+':
        color = 0x8080;
        oppositeColor = 0x8000;
        oppositeSign = '-';
        break;
    case '-':
        color = 0x8000;
        oppositeColor = 0x8080;
        oppositeSign = '+';
        break;
    }
    font_set_face(1);
    font_set_tint(color);
    if (!g_gtmain_split_screen_flag) {
        int y = g_gtmain_finish_phase ? 106 : 82;
        font_draw_mono_string(ot, 120, y, text);
    } else {
        font_draw_mono_string(ot, 120, 82, text);
        *text = oppositeSign;
        font_set_tint(oppositeColor);
        font_draw_mono_string(ot, 120, 190, text);
        *text = sign;
    }
}
