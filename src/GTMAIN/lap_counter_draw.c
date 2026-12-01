struct LapCounterCarSlot {
    unsigned char pad[0x60];
    short lap;
};
extern short g_gtmain_race_lap_limit;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gtmain_hud_lap_label[];
#else
const char k_gtmain_hud_lap_label[4] = "LAP";
#endif
void font_set_tint(int);
void font_set_face(int);
void font_printf(void *, int, int, char *);
void crt_sprintf_gtos_alias(char *, char *, int, int);
void font_print_string(void *, int, int, char *);

void draw_lap_counter(void *a0, int a1, int a2, struct LapCounterCarSlot *a3)
{
    char buf[32];
    int lap = a3->lap;
    int total;
    if (lap <= 0) {
        lap = 1;
    }
    total = (g_gtmain_race_lap_limit > 0) ? g_gtmain_race_lap_limit : lap;
    if (lap > total) {
        lap = total;
    }
    if (lap >= 100) {
        lap = 99;
    }
    if (total >= 100) {
        total = 99;
    }
    font_set_tint(16512);
    font_set_face(1);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(a0, a1, a2, k_gtmain_hud_lap_label);
#else
    font_printf(a0, a1, a2, k_gtmain_hud_lap_label);
#endif
    crt_sprintf_gtos_alias(buf, "%d/%d", lap, total);
    font_set_face(2);
    font_print_string(a0, a1, a2 + 9, buf);
}
