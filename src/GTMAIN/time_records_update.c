/* Update of the Records screen showing course times: moves the course grid and leaves on either button pair. */
extern char *g_gtmain_menu_runner_ptr;
extern char g_gtmain_records_course_grid_state[];
void menu_bgm_poll(void);
void tab_bar_input(char *, char *);
void menu_play_sfx_gtmain(int);

int time_records_update(void)
{
    char *pad = g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (pad[0] != 0) {
        unsigned short buttons;
        tab_bar_input(g_gtmain_records_course_grid_state, pad + 2);
        buttons = *(unsigned short *)(pad + 6);
        if (buttons & 0x6000) {
            menu_play_sfx_gtmain(4);
            ret = 1;
        }
        if (buttons & 0x9000) {
            menu_play_sfx_gtmain(2);
            ret = 1;
        }
    }
    return ret;
}
