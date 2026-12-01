/* Tune pit menu init: qualifying or race wording for its rows, help and prompts. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092448[];
#endif
extern char k_gtmain_jp_qualify_entry_title[];
extern char k_gtmain_jp_race_grid_title[];
extern char k_gtmain_jp_qualify_pit_title[];
extern char k_gtmain_jp_race_pit_title[];
extern char k_gtmain_jp_help_start_qualify[];
extern char k_gtmain_jp_help_skip_qualify[];
extern char k_gtmain_jp_help_exit_race[];
extern char k_gtmain_jp_help_entry_list[];
extern char k_gtmain_jp_help_check_grid[];
extern int g_gtmain_pit_menu_start_label_ptr;
extern unsigned char g_gtmain_pit_menu_setting_row_flags;
extern int g_gtmain_pit_menu_grid_label_ptr;
extern char g_gtmain_pit_scroll_menu[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_start_qualify_prompt[];
extern char g_gtmain_pitmenu_locale_text_bank[];
#endif
extern char *g_gtmain_pit_menu_help_texts;

extern int g_gtmain_pit_menu_grid_help_ptr;
extern int g_gtmain_pit_menu_exit_help_ptr;
extern int g_gtmain_pit_screen_title_ptr;
struct MenuChoice {
    char *text[3];
    signed char cursor;
    signed char timer;
};
extern struct MenuChoice g_gtmain_pit_choice_start_confirm;
extern struct MenuChoice g_gtmain_pit_choice_exit_confirm;
extern int g_gtmain_entry_grid_title_ptr;
extern int g_gtmain_tune_submenu_state;
extern int g_gtmain_tune_mc_reload_pending;
extern int g_gtmain_pit_menu_status;
extern int g_gtmain_active_event_kind;
extern int g_gtmain_active_series_or_license_class;
void menu_bgm_play();
void scroll_menu_reset_gtmain();
void tune_car_info_init();
void set_part_masks();

extern char k_gtmain_pit_str_entry_list[];
extern char k_gtmain_str_pit_start_qualify[];
extern char k_gtmain_str_confirm_skip_qualify[];
extern char k_gtmain_str_confirm_start_qualify[];
extern char k_gtmain_pit_str_check_grid[];
extern char k_gtmain_pit_str_start_race[];
extern char k_gtmain_str_confirm_exit_champ[];
extern char k_gtmain_str_confirm_start_race[];

int tune_pit_init(void)
{
    char **help;
    int mode;
    unsigned char flags;
    unsigned char v4;
    int kept;
    unsigned char v6;

    help = &g_gtmain_pit_menu_help_texts;
    *(char *)&g_gtmain_tune_mc_reload_pending = 0;
    *(char *)&g_gtmain_tune_submenu_state = 0;
    tune_car_info_init();
    set_part_masks();
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_pit_screen_title_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x43);
    g_gtmain_entry_grid_title_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x12);
    *(int *)&g_gtmain_pit_choice_start_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x1c);
    *(int *)&g_gtmain_pit_choice_exit_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x57);
    g_gtmain_pit_menu_start_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x151);
    g_gtmain_pit_menu_grid_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x18f);
    g_gtmain_pit_menu_exit_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x414);
    *help = g_gtmain_pitmenu_locale_text_bank + 0x3b0;
    mode = *(char *)&g_gtmain_pit_menu_status;
    g_gtmain_pit_menu_grid_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x442);
    if (mode == 0) {
        g_gtmain_pit_screen_title_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x26);
        g_gtmain_entry_grid_title_ptr = (int)g_gtmain_pitmenu_locale_text_bank;
        *(int *)&g_gtmain_pit_choice_start_confirm = (int)g_gtmain_str_start_qualify_prompt;
        *(int *)&g_gtmain_pit_choice_exit_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x3b);
        g_gtmain_pit_menu_start_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x137);
        g_gtmain_pit_menu_grid_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x17a);
        g_gtmain_pit_menu_exit_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x3f9);
        *help = g_gtmain_pitmenu_locale_text_bank + 0x3a0;
        g_gtmain_pit_menu_grid_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x428);
    }
#else
    g_gtmain_pit_screen_title_ptr = (int)k_gtmain_jp_race_pit_title;
    g_gtmain_entry_grid_title_ptr = (int)k_gtmain_jp_race_grid_title;
    *(int *)&g_gtmain_pit_choice_start_confirm = (int)k_gtmain_str_confirm_start_race;
    *(int *)&g_gtmain_pit_choice_exit_confirm = (int)k_gtmain_str_confirm_exit_champ;
    g_gtmain_pit_menu_start_label_ptr = (int)k_gtmain_pit_str_start_race;
    g_gtmain_pit_menu_grid_label_ptr = (int)k_gtmain_pit_str_check_grid;
    g_gtmain_pit_menu_exit_help_ptr = (int)k_gtmain_jp_help_exit_race;
    *help = g_jp_str_80092448;
    mode = *(char *)&g_gtmain_pit_menu_status;
    g_gtmain_pit_menu_grid_help_ptr = (int)k_gtmain_jp_help_check_grid;
    if (mode == 0) {
        g_gtmain_pit_screen_title_ptr = (int)k_gtmain_jp_qualify_pit_title;
        g_gtmain_entry_grid_title_ptr = (int)k_gtmain_jp_qualify_entry_title;
        *(int *)&g_gtmain_pit_choice_start_confirm = (int)k_gtmain_str_confirm_start_qualify;
        *(int *)&g_gtmain_pit_choice_exit_confirm = (int)k_gtmain_str_confirm_skip_qualify;
        g_gtmain_pit_menu_start_label_ptr = (int)k_gtmain_str_pit_start_qualify;
        g_gtmain_pit_menu_grid_label_ptr = (int)k_gtmain_pit_str_entry_list;
        g_gtmain_pit_menu_exit_help_ptr = (int)k_gtmain_jp_help_skip_qualify;
        *help = k_gtmain_jp_help_start_qualify;
        g_gtmain_pit_menu_grid_help_ptr = (int)k_gtmain_jp_help_entry_list;
    }
#endif
    flags = g_gtmain_pit_menu_setting_row_flags;
    v4 = *(unsigned char *)&g_gtmain_active_event_kind;
    kept = flags & 0x3f;
    g_gtmain_pit_menu_setting_row_flags = kept;
    v6 = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    if (((unsigned char)((v4 ^ 3) == 0) & (unsigned char)((v6 ^ 4) == 0)) != 0) {
        g_gtmain_pit_menu_setting_row_flags = (char)(kept | 0x40);
    }
    menu_bgm_play(0x10);
    scroll_menu_reset_gtmain(g_gtmain_pit_scroll_menu);
    return 0;
}
