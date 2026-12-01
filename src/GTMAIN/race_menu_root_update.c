extern int g_gtmain_next_menu_screen_ptr;
extern char g_gtmain_menu_transition_timer[];
extern int g_gtmain_menu_transition_phase;
int menu_stack_push();

int race_menu_root_update(void)
{
    int v1;
    int v2;
    int v3;

    v1 = *(char *)&g_gtmain_menu_transition_phase;
    v2 = 0;
    if (v1 == 0) {
        menu_stack_push(g_gtmain_next_menu_screen_ptr);
        v2 = 3;
    } else {
        v3 = *(unsigned char *)g_gtmain_menu_transition_timer - 0x1;
        *(char *)g_gtmain_menu_transition_timer = v3;
        if (v3 << 0x18 <= 0) {
            v2 = 7;
        }
    }
    return v2;
}
