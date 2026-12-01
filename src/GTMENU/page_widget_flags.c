struct NameValue {
    char *name;
    int value;
};

extern const char g_menu_key_0[];
extern const char g_menu_key_1[];
extern const char g_menu_key_2[];
extern const char g_menu_key_3[];
extern const char g_menu_key_4[];
extern const char g_menu_key_5[];
extern const char g_menu_key_6[];
extern const char g_menu_key_7[];
extern const char g_menu_key_8[];
extern const char g_menu_key_9[];
extern const char g_menu_key_10[];
extern const char g_menu_key_11[];
extern const char g_menu_key_12[];
extern const char g_menu_key_13[];
extern const char g_menu_key_14[];
extern const char g_menu_key_15[];
extern const char g_menu_key_16[];
extern const char g_menu_key_17[];
extern const char g_menu_key_18[];
extern const char g_menu_key_19[];
extern const char g_menu_key_20[];
extern const char g_menu_key_21[];
extern const char g_menu_key_22[];
extern const char g_menu_key_23[];
extern const char g_menu_key_24[];
extern const char g_menu_key_25[];
extern const char g_menu_key_26[];
extern const char g_menu_key_27[];

char g_gtmenu_hide_carspec2_link = 0;
char g_gtmenu_hifi_mode_locked = 0;
int g_gtmenu_press_button_blink_timer = 0;
struct NameValue g_gtmenu_special_link_table[29] = {
    { (char *)g_menu_key_0, 11 },
    { (char *)g_menu_key_1, 12 },
    { (char *)g_menu_key_2, 13 },
    { (char *)g_menu_key_3, 54 },
    { (char *)g_menu_key_4, 51 },
    { (char *)g_menu_key_5, 0 },
    { (char *)g_menu_key_6, 52 },
    { (char *)g_menu_key_7, 53 },
    { (char *)g_menu_key_8, 1 },
    { (char *)g_menu_key_9, 2 },
    { (char *)g_menu_key_10, 3 },
    { (char *)g_menu_key_11, 4 },
    { (char *)g_menu_key_12, 5 },
    { (char *)g_menu_key_13, 6 },
    { (char *)g_menu_key_14, 7 },
    { (char *)g_menu_key_15, 8 },
    { (char *)g_menu_key_16, 9 },
    { (char *)g_menu_key_17, 10 },
    { (char *)g_menu_key_18, 0 },
    { (char *)g_menu_key_19, 0 },
    { (char *)g_menu_key_20, 0 },
    { (char *)g_menu_key_21, 0 },
    { (char *)g_menu_key_22, 0 },
    { (char *)g_menu_key_23, 0 },
    { (char *)g_menu_key_24, 0 },
    { (char *)g_menu_key_25, 664 },
    { (char *)g_menu_key_26, 0 },
    { (char *)g_menu_key_27, 0 },
    { 0, 56 },
};

void page_set_carspec2_hidden(char hidden)
{
    g_gtmenu_hide_carspec2_link = hidden;
}

void page_set_hifi_locked(int locked)
{
    g_gtmenu_hifi_mode_locked = locked;
}
