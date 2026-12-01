/* Tune setting screen input: confirming the setting applies it to the car. */
extern int g_gtmain_setup_selected_category;
extern int g_gtmain_active_slider_menu;
extern int g_gtmain_tune_setup_tab_index;
extern char *g_gtmain_menu_runner_ptr;
void menu_set_fade_speed();
void menu_play_sfx_gtmain();
void menu_bgm_poll();
int tune_setting_write();
int setting_slider_input();

int tune_setting_input(void)
{
    char *input = g_gtmain_menu_runner_ptr;
    int result, status;

    menu_bgm_poll();
    result = 0;
    if (*input != 0) {
        menu_set_fade_speed(1);
        status = setting_slider_input((int)&g_gtmain_active_slider_menu, input + 2);
        if (status != -2) {
            /* kept: the plain form compiles differently; cause not established */
            if (status < -1 && status == -3) {
                menu_play_sfx_gtmain(4);
                result = 1;
                tune_setting_write(*(char *)&g_gtmain_setup_selected_category, *(char *)&g_gtmain_tune_setup_tab_index);
            }
        } else {
            menu_play_sfx_gtmain(2);
            result = 1;
        }
    }
    return result;
}
