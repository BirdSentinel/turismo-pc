#ifdef VERSION_US
extern char g_gtos_opt_page_carousel_west[];
extern int g_gtos_opt_subpage_edit_mode_us;
extern char g_gtos_active_options_ptr[];
extern char g_gtos_us_options_struct_buf[];
void shell_xa_play();
void menu_list_reset();

int options_enter_us(void)
{
    *(char *)&g_gtos_opt_subpage_edit_mode_us = 0;
    *(int *)&g_gtos_active_options_ptr = (int)g_gtos_us_options_struct_buf;
    menu_list_reset((int)g_gtos_opt_page_carousel_west);
    shell_xa_play(7);
    return 0;
}
#endif
