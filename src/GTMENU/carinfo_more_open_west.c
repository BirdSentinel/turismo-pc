/* The Western car-info screen's "more" pages: ci<car code>.htm, ci<car code>2.htm and
   ci<car code>3.htm, which cars with an 'r' fifth code letter or a '-' second one lack. */
#include "car_db.h"

int car_has_more_info(const char *code)
{
    int has_more = 1;

    if (code[4] == 'r' || code[1] == '-')
        has_more = 0;
    return has_more;
}

short g_gtmenu_carinfo_more_ret_page = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tg_gtmenu_carinfo_more_return_page\ng_gtmenu_carinfo_more_return_page = g_gtmenu_carinfo_more_ret_page\n");
#endif
static char g_gtmenu_carinfo_more_opt = 0;
static const unsigned short *g_gtmenu_carinfo_more_car_ptr = 0;
extern void (*g_gtmenu_us_more_info_prev_handler)();
extern char g_gtmenu_us_carinfo_page1_name[];
extern char g_gtmenu_us_carinfo_page3_name[];
extern struct {
    char unk0[20];
    void (*volatile handler)();
    char unk18[8];
    unsigned short previous;
    unsigned short unk22;
    volatile unsigned short current;
} g_gtmenu_us_nav_state;
extern char g_gtmenu_us_carinfo_page2_name[];

void load_menu_page(char *);
void car_preview_set_pitch_gtmenu(int);
void carinfo_more_event();
char *crt_strcpy(char *, const char *);
char *crt_strcat(char *, const char *);

void carinfo_more_open(const unsigned short *car, int page, char option)
{
    struct CarDbEntry *entries = car_db_get_table(13)->entries;
    unsigned short index = (*car & 0xfff) - 1;
    const char *code = entries[index].code;

    if (car_has_more_info(code)) {
        void (*volatile *handler)() = &g_gtmenu_us_nav_state.handler;
        void (*previous)() = *handler;

        g_gtmenu_carinfo_more_ret_page = page;
        g_gtmenu_carinfo_more_opt = option;
        g_gtmenu_carinfo_more_car_ptr = car;
        g_gtmenu_us_more_info_prev_handler = previous;
        crt_strcpy(g_gtmenu_us_carinfo_page1_name, "ci");
        crt_strcat(g_gtmenu_us_carinfo_page1_name, code);
        crt_strcpy(g_gtmenu_us_carinfo_page2_name, g_gtmenu_us_carinfo_page1_name);
        crt_strcat(g_gtmenu_us_carinfo_page2_name, "2");
        crt_strcpy(g_gtmenu_us_carinfo_page3_name, g_gtmenu_us_carinfo_page1_name);
        crt_strcat(g_gtmenu_us_carinfo_page3_name, "3");
        crt_strcat(g_gtmenu_us_carinfo_page1_name, ".htm");
        crt_strcat(g_gtmenu_us_carinfo_page2_name, ".htm");
        crt_strcat(g_gtmenu_us_carinfo_page3_name, ".htm");
        car_preview_set_pitch_gtmenu(-10);
        g_gtmenu_us_nav_state.previous = g_gtmenu_us_nav_state.current;
        *handler = carinfo_more_event;
        g_gtmenu_us_nav_state.current = 48;
        load_menu_page(g_gtmenu_us_carinfo_page1_name);
    }
}
