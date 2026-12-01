void draw_menu_icon(int, int, int, int);
int crt_sprintf_gtos_alias(char *, char *, int);
void menu_font_set_color(int);
void menu_font_select(int);
void menu_font_draw_text(int, int, int, char *);

static void draw_trophy_or_rank(int ot, short x, short y, int rank)
{
    char buf[8];

    if (rank <= 0) {
        return;
    }
    switch (rank) {
    case 1:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_menu_icon(ot, x, y, 19);
#else
        draw_menu_icon(ot, x, y, 17);
#endif
        break;
    case 2:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_menu_icon(ot, x, y, 20);
#else
        draw_menu_icon(ot, x, y, 18);
#endif
        break;
    case 3:
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_menu_icon(ot, x, y, 21);
#else
        draw_menu_icon(ot, x, y, 19);
#endif
        break;
    default:
        crt_sprintf_gtos_alias(buf, "%d", rank);
        menu_font_set_color(0x00185880);
        menu_font_select(1);
        menu_font_draw_text(ot, x + 6, y + 5, buf);
        break;
    }
}

extern short g_gtmenu_event_badge_blink_timer;
extern unsigned short g_gtmenu_cur_page_id;
int license_get_award(int);
static void draw_trophy_or_rank(int, short, short, int);

#ifdef VERSION_US
int get_race_trophy_us(int);
#define GET_FLAG_22E30 get_race_trophy_us
#elif defined(VERSION_EU)
int get_race_trophy_eu(int);
#define GET_FLAG_22E30 get_race_trophy_eu
#else
int get_race_trophy(int);
#define GET_FLAG_22E30 get_race_trophy
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#define ICON_22E30 0x17
#else
#define ICON_22E30 0x15
#endif

#ifdef VERSION_EU
#define Y_OFF_22E30 16
#else
#define Y_OFF_22E30 0
#endif

void draw_event_trophies(int ot)
{
    short y;
    int id = g_gtmenu_cur_page_id;

    if (g_gtmenu_event_badge_blink_timer >= 60) {
        g_gtmenu_event_badge_blink_timer = 0;
    }
    g_gtmenu_event_badge_blink_timer++;

    if (id == 0x12) {
        if (g_gtmenu_event_badge_blink_timer < 30) {
            y = 142 + Y_OFF_22E30;
            if (license_get_award(1)) {
                draw_menu_icon(ot, 0xb7, y, ICON_22E30);
                draw_menu_icon(ot, 0x13d, y, ICON_22E30);
                draw_menu_icon(ot, 0x1c4, y, ICON_22E30);
                draw_menu_icon(ot, 0x24b, y, ICON_22E30);
            }
            y += 158;
            if (license_get_award(2)) {
                draw_menu_icon(ot, 0xf0, y, ICON_22E30);
                draw_menu_icon(ot, 0x172, y, ICON_22E30);
                draw_menu_icon(ot, 0x1f9, y, ICON_22E30);
            }
        }
        draw_trophy_or_rank(ot, 0x7f, 0x68 + Y_OFF_22E30, GET_FLAG_22E30(7));
        draw_trophy_or_rank(ot, 0x104, 0x68 + Y_OFF_22E30, GET_FLAG_22E30(8));
        draw_trophy_or_rank(ot, 0x18b, 0x68 + Y_OFF_22E30, GET_FLAG_22E30(9));
        draw_trophy_or_rank(ot, 0x211, 0x68 + Y_OFF_22E30, GET_FLAG_22E30(6));
        draw_trophy_or_rank(ot, 0xc1, 0x106 + Y_OFF_22E30, GET_FLAG_22E30(16));
        draw_trophy_or_rank(ot, 0x148, 0x106 + Y_OFF_22E30, GET_FLAG_22E30(17));
        draw_trophy_or_rank(ot, 0x1cd, 0x106 + Y_OFF_22E30, GET_FLAG_22E30(18));
    } else if (id == 0x13) {
        if (g_gtmenu_event_badge_blink_timer < 30) {
            y = 138 + Y_OFF_22E30;
            if (license_get_award(2)) {
                draw_menu_icon(ot, 0xda, y, ICON_22E30);
            }
            if (license_get_award(3)) {
                draw_menu_icon(ot, 0x176, y, ICON_22E30);
                draw_menu_icon(ot, 0x212, y, ICON_22E30);
            }
            y += 155;
            if (license_get_award(2)) {
                draw_menu_icon(ot, 0xdc, y, ICON_22E30);
            }
            if (license_get_award(3)) {
                draw_menu_icon(ot, 0x178, y, ICON_22E30);
                draw_menu_icon(ot, 0x214, y, ICON_22E30);
            }
        }
        draw_trophy_or_rank(ot, 0xa2, 0x60 + Y_OFF_22E30, GET_FLAG_22E30(15));
        draw_trophy_or_rank(ot, 0x13f, 0x60 + Y_OFF_22E30, GET_FLAG_22E30(19));
        draw_trophy_or_rank(ot, 0x1d9, 0x60 + Y_OFF_22E30, GET_FLAG_22E30(20));
        draw_trophy_or_rank(ot, 0xa2, 0xfc + Y_OFF_22E30, GET_FLAG_22E30(4));
        draw_trophy_or_rank(ot, 0x13e, 0xfc + Y_OFF_22E30, GET_FLAG_22E30(5));
        draw_trophy_or_rank(ot, 0x1da, 0xfc + Y_OFF_22E30, GET_FLAG_22E30(21));
    } else if (id == 0x0d) {
        if (g_gtmenu_event_badge_blink_timer < 30) {
            y = 111 + Y_OFF_22E30;
            if (license_get_award(1)) {
                draw_menu_icon(ot, 0x192, y, ICON_22E30);
            }
            if (license_get_award(2)) {
                draw_menu_icon(ot, 0x233, y, ICON_22E30);
            }
            y += 170;
            if (license_get_award(2)) {
                draw_menu_icon(ot, 0x192, y, ICON_22E30);
            }
            if (license_get_award(3)) {
                draw_menu_icon(ot, 0x233, y, ICON_22E30);
            }
        }
        draw_trophy_or_rank(ot, 0x15e, 0x3f + Y_OFF_22E30, GET_FLAG_22E30(0));
        draw_trophy_or_rank(ot, 0x1fc, 0x3f + Y_OFF_22E30, GET_FLAG_22E30(1));
        draw_trophy_or_rank(ot, 0x15d, 0xed + Y_OFF_22E30, GET_FLAG_22E30(2));
        draw_trophy_or_rank(ot, 0x1fc, 0xed + Y_OFF_22E30, GET_FLAG_22E30(3));
    }
}
