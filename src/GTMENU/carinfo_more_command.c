extern char g_gtmenu_jp_carinfo_page1_htm[];
extern char g_gtmenu_jp_carinfo_page2_htm[];
extern char g_gtmenu_jp_carinfo_page3_htm[];
extern char *g_gtmenu_hovered_link_cmd;

void menu_play_sfx_gtmenu(int);
void load_menu_page(char *);
int carinfo_more_close(void);
int strcmp(const char *, const char *);
int gtmenu_strcasecmp(const char *, const char *);

int carinfo_more_command(void)
{
    int handled = 0;
    char *name = g_gtmenu_hovered_link_cmd;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (strcmp(name, "INFO_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        handled = 1;
        carinfo_more_close();
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page1_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page1_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page2_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page2_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page3_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page3_htm);
    } else if (name != 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(name);
    } else {
        menu_play_sfx_gtmenu(6);
    }
#else
    if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page1_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page1_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page2_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page2_htm);
    } else if (gtmenu_strcasecmp(name, g_gtmenu_jp_carinfo_page3_htm) == 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(g_gtmenu_jp_carinfo_page3_htm);
    } else if (strcmp(name, "INFO_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        handled = 1;
        carinfo_more_close();
    } else if (name != 0) {
        menu_play_sfx_gtmenu(5);
        load_menu_page(name);
    } else {
        menu_play_sfx_gtmenu(6);
    }
#endif
    return handled;
}
