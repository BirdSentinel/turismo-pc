extern int g_gtmenu_race_info_page_id;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_us_loc_str_buf[];
char *k_gtmenu_prize_rank_labels[7] = {
    g_gtmenu_us_loc_str_buf + 0x9b, g_gtmenu_us_loc_str_buf + 0xa0, g_gtmenu_us_loc_str_buf + 0xa5, g_gtmenu_us_loc_str_buf + 0xaa,
    g_gtmenu_us_loc_str_buf + 0xaf, g_gtmenu_us_loc_str_buf + 0xb4, g_gtmenu_us_loc_str_buf + 0xb9,
};
#else
extern const char k_gtmenu_race_info_rank_6th[];
extern const char k_gtmenu_race_info_rank_5th[];
extern const char k_gtmenu_race_info_rank_4th[];
extern const char k_gtmenu_race_info_rank_3rd[];
extern const char k_gtmenu_race_info_rank_2nd[];
extern const char k_gtmenu_race_info_rank_1st[];
extern const char k_gtmenu_race_info_rank_pole[];
char *k_gtmenu_prize_rank_labels[7] = {
    (char *)k_gtmenu_race_info_rank_pole, (char *)k_gtmenu_race_info_rank_1st, (char *)k_gtmenu_race_info_rank_2nd, (char *)k_gtmenu_race_info_rank_3rd,
    (char *)k_gtmenu_race_info_rank_4th, (char *)k_gtmenu_race_info_rank_5th, (char *)k_gtmenu_race_info_rank_6th,
};
#endif
static int k_gtmenu_prize_sunday_cup[8] = { 150000, 300000, 100000, 50000, 40000, 30000, 20000, 1500000 };
static int k_gtmenu_prize_clubman_cup[8] = { 250000, 700000, 500000, 200000, 100000, 70000, 50000, 2000000 };
static int k_gtmenu_prize_gt_cup[8] = { 500000, 1000000, 700000, 300000, 200000, 100000, 50000, 2500000 };
static int k_gtmenu_prize_gt_world_cup[8] = { 1000000, 2000000, 1000000, 500000, 300000, 200000, 100000, 5000000 };
static int k_gtmenu_prize_ff_challenge[8] = { 150000, 500000, 200000, 150000, 100000, 50000, 30000, 1000000 };
static int k_gtmenu_prize_fr_challenge[8] = { 150000, 500000, 200000, 150000, 100000, 50000, 30000, 1000000 };
static int k_gtmenu_prize_4wd_challenge[8] = { 150000, 500000, 200000, 150000, 100000, 50000, 30000, 1000000 };
static int k_gtmenu_prize_tuned_speed[8] = { 1000000, 5000000, 3000000, 2000000, 1000000, 500000, 100000, 10000000 };
static int k_gtmenu_prize_normal_speed[8] = { 1000000, 5000000, 1000000, 500000, 400000, 200000, 50000, 10000000 };
static int k_gtmenu_prize_lightweight_cup[8] = { 200000, 500000, 300000, 250000, 200000, 100000, 50000, 1000000 };
static int k_gtmenu_prize_regional_cups[8] = { 300000, 1000000, 700000, 500000, 200000, 100000, 50000, 2000000 };
static int k_gtmenu_prize_megaspeed_cup[8] = { 500000, 1500000, 1000000, 500000, 200000, 100000, 50000, 3000000 };
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_loc_champ_info_heading[];
#endif

void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_measure_text(int, char *);
void menu_font_draw_text(int, int, int, char *);
void font_print_amount(void *, int, int, int, long long);
void crt_sprintf_gtos_alias();

#ifdef VERSION_EU
#define Y_BASE 16
#else
#define Y_BASE 0
#endif

void race_info_draw(int ot)
{
    int *prize = 0;
    char *courses = 0;
    char *course_names[22] = {
        "AutumnRing Mini",
        "AutumnRing",
        "Grand Valley East",
        "Grand Valley SpeedWay",
        "Trial Mountain",
        "Deep Forest Racing Way",
        "High Speed Ring",
        "Special Stage Route 5",
        "Special Stage Route 11",
        "Clubman Stage Route 5",
        "Test Course",
        "AutumnRing Mini II",
        "AutumnRing II",
        "Grand Valley East II",
        "Grand Valley SpeedWay II",
        "Trial Mountain II",
        "Deep Forest Racing Way II",
        "High Speed Ring II",
        "Special Stage Route 5 II",
        "Special Stage Route 11 II",
        "Clubman Stage Route 5 II",
        "Test Course II",
    };
    char c0[] = { 0, 6, 2, -1 };
    char c1[] = { 1, 9, 4, -1 };
    char c2[] = { 3, 5, 7, 4, -1 };
    char c3[] = { 6, 4, 3, 7, 5, 8, -1 };
    char c6[] = { 11, 13, 20, 16, 8, -1 };
    char c7[] = { 17, 14, 20, 12, 19, -1 };
    char c8[] = { 11, 9, 16, -1 };
    char c11[] = { 15, 3, 18, -1 };
    char c9[] = { 16, 2, 8, -1 };
    char c10[] = { 13, 5, 14, -1 };
    char c13[] = { 15, 7, 6, 13, 8, -1 };
    char c12[] = { 6, 10, 17, -1 };
    char buf[64];
    char num_buf[8];
    char *title;
    int x;
    int y;
    int dx;
    int i;

    switch ((short)(*(unsigned short *)&g_gtmenu_race_info_page_id - 14)) {
    case 0:
        prize = k_gtmenu_prize_sunday_cup;
        courses = c0;
        break;
    case 1:
        prize = k_gtmenu_prize_clubman_cup;
        courses = c1;
        break;
    case 2:
        prize = k_gtmenu_prize_gt_cup;
        courses = c2;
        break;
    case 3:
        prize = k_gtmenu_prize_gt_world_cup;
        courses = c3;
        break;
    case 6:
        prize = k_gtmenu_prize_normal_speed;
        courses = c6;
        break;
    case 7:
        prize = k_gtmenu_prize_tuned_speed;
        courses = c7;
        break;
    case 8:
        prize = k_gtmenu_prize_lightweight_cup;
        courses = c8;
        break;
    case 9:
        prize = k_gtmenu_prize_ff_challenge;
        courses = c9;
        break;
    case 10:
        prize = k_gtmenu_prize_fr_challenge;
        courses = c10;
        break;
    case 11:
        prize = k_gtmenu_prize_4wd_challenge;
        courses = c11;
        break;
    case 12:
        prize = k_gtmenu_prize_megaspeed_cup;
        courses = c12;
        break;
    case 13:
    case 14:
    case 15:
        courses = c13;
        prize = k_gtmenu_prize_regional_cups;
        break;
    }

    menu_font_set_color(0x808080);
    menu_font_select(1);
#if defined(VERSION_US) || defined(VERSION_EU)
    title = g_gtmenu_loc_champ_info_heading;
#else
    title = "CHAMPIONSHIP INFORMATION";
#endif
    menu_font_draw_text(ot, (640 - menu_font_measure_text(1, title)) / 2, 86 + Y_BASE, title);

    x = 82;
    menu_font_set_color(0x6580);
    menu_font_select(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 150 + Y_BASE, g_gtmenu_loc_champ_info_heading + 28);
#else
    menu_font_draw_text(ot, x, 150 + Y_BASE, "- Courses -");
#endif
    y = 170 + Y_BASE;
    menu_font_set_color(0x808080);
    menu_font_select(0);
    for (i = 0; courses[i] != -1; i++) {
        crt_sprintf_gtos_alias(num_buf, "%d.", i + 1);
        crt_sprintf_gtos_alias(buf, "%s", course_names[(int)courses[i]]);
        menu_font_draw_text(ot, x, y, num_buf);
        menu_font_draw_text(ot, x + 30, y, buf);
        y += 20;
    }

    dx = 200;
    x = 402;
    menu_font_set_color(0x6580);
    menu_font_select(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 150 + Y_BASE, g_gtmenu_loc_champ_info_heading + 45);
#else
    menu_font_draw_text(ot, x, 150 + Y_BASE, "- P.P. Bonus -");
#endif
    menu_font_set_color(0x808080);
    menu_font_select(0);
    font_print_amount((void *)ot, x + dx, 170 + Y_BASE, 1, (unsigned int)prize[0]);

    menu_font_set_color(0x6580);
    menu_font_select(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 190 + Y_BASE, g_gtmenu_loc_champ_info_heading + 67);
#else
    menu_font_draw_text(ot, x, 190 + Y_BASE, "- Champion Bonus -");
#endif
    menu_font_set_color(0x808080);
    menu_font_select(0);
    font_print_amount((void *)ot, x + dx, 210 + Y_BASE, 1, (unsigned int)prize[7]);

    menu_font_set_color(0x6580);
    menu_font_select(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    menu_font_draw_text(ot, x, 230 + Y_BASE, g_gtmenu_loc_champ_info_heading + 89);
#else
    menu_font_draw_text(ot, x, 230 + Y_BASE, "- Race Bonus -");
#endif
    y = 250 + Y_BASE;
    for (i = 1; i < 7; i++) {
        menu_font_set_color(0x808080);
        menu_font_select(0);
        menu_font_draw_text(ot, x, y, k_gtmenu_prize_rank_labels[i]);
        menu_font_set_color(0x808080);
        menu_font_select(0);
        font_print_amount((void *)ot, x + dx, y, 1, (unsigned int)prize[i]);
        y += 20;
    }

    menu_font_draw_text(ot, 0, 0, "");
}
