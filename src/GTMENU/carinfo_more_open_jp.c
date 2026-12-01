typedef struct {
    char name[16];
    unsigned char tail_padding[432];
} CarInfoEntry;

extern int g_gtmenu_carinfo_more_return_page;
extern char g_gtmenu_carinfo_more_option;
extern const unsigned short *g_gtmenu_carinfo_more_car;
extern int g_gtmenu_jp_carinfo_prev_handler;
extern char g_gtmenu_jp_carinfo_page1_htm[];
extern char g_gtmenu_jp_carinfo_page2_htm[];
extern char g_gtmenu_jp_carinfo_page3_htm[];
extern int g_gtmenu_active_event_handler;
extern unsigned short g_gtmenu_prev_page_id;
extern volatile unsigned short g_gtmenu_cur_page_id;

int car_db_get_table(int);
void load_menu_page(char *);
void car_preview_set_pitch_gtmenu(int);
void carinfo_more_event();
char *crt_strcpy(char *, const char *);
char *crt_strcat(char *, const char *);

void carinfo_more_open_jp(const unsigned short *car, int page, char option)
{
    int base = car_db_get_table(13) + 24;
    unsigned short index = (*car & 0xfff) - 1;
    unsigned int offset = index * sizeof(CarInfoEntry);
    const char *name = (const char *)(offset + base);

    if (name[4] != 'r' && name[1] != '-') {
        volatile int *handler = &g_gtmenu_active_event_handler;
        int previous = *handler;
        unsigned short previousPage;

        *(short *)&g_gtmenu_carinfo_more_return_page = page;
        g_gtmenu_carinfo_more_option = option;
        g_gtmenu_carinfo_more_car = car;
        g_gtmenu_jp_carinfo_prev_handler = previous;
        crt_strcpy(g_gtmenu_jp_carinfo_page1_htm, "ci");
        crt_strcat(g_gtmenu_jp_carinfo_page1_htm, name);
        crt_strcpy(g_gtmenu_jp_carinfo_page2_htm, g_gtmenu_jp_carinfo_page1_htm);
        crt_strcat(g_gtmenu_jp_carinfo_page2_htm, "2");
        crt_strcpy(g_gtmenu_jp_carinfo_page3_htm, g_gtmenu_jp_carinfo_page1_htm);
        crt_strcat(g_gtmenu_jp_carinfo_page3_htm, "3");
        crt_strcat(g_gtmenu_jp_carinfo_page1_htm, ".htm");
        crt_strcat(g_gtmenu_jp_carinfo_page2_htm, ".htm");
        crt_strcat(g_gtmenu_jp_carinfo_page3_htm, ".htm");
        car_preview_set_pitch_gtmenu(-10);
        previousPage = g_gtmenu_cur_page_id;
        *handler = (int)carinfo_more_event;
        g_gtmenu_cur_page_id = 48;
        g_gtmenu_prev_page_id = previousPage;
        load_menu_page(g_gtmenu_jp_carinfo_page1_htm);
    }
}
