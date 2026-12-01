extern int g_gtos_root_child_screen_eu;
extern char g_gtos_exit_fade_timer_eu[];
extern int g_gtos_root_exiting_flag_eu;
int menu_push_screen();

int root_screen_update(void)
{
    int v1;
    int v2;
    int v3;

    v1 = *(char *)&g_gtos_root_exiting_flag_eu;
    v2 = 0;
    if (v1 == 0) {
        menu_push_screen(g_gtos_root_child_screen_eu);
        v2 = 3;
    } else {
        v3 = *(unsigned char *)g_gtos_exit_fade_timer_eu - 0x1;
        *(char *)g_gtos_exit_fade_timer_eu = v3;
        if (v3 << 0x18 <= 0) {
            v2 = 7;
        }
    }
    return v2;
}
