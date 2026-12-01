extern signed char *g_gtos_active_menu_ctx;
extern char g_gtos_quick_arcade_menu[];
extern char g_gtos_arcade_difficulty_screen[];
extern char g_gtos_maker_select_screen[];
extern char g_gtos_2p_machine_select_screen[];
extern char g_gtos_mc_screen_desc[];
extern void *k_gtos_clear_info_screen_desc[];
extern signed char g_gtos_menu_cmd_mode;
extern signed char g_gtos_mc_bg_tint_mode;
extern signed char g_gtos_arcade_exit_action;
void arcade_xa_poll(void);
void arcade_mc_bg_draw(int, int, int, int);
int scroll_menu_poll(char *, signed char *);
void arcade_xa_stop(void);
void menu_play_sfx(int);
void menu_push_screen(char *);
void arcade_set_screen_colors(int);
void mc_setup_game_data(int, void (*)(void), void (*)(int, int, int, int));

int arcade_top_update(void)
{
    register int r __asm__("$16") = 0;
    register signed char *p __asm__("$17") = g_gtos_active_menu_ctx;

    arcade_xa_poll();
    if (*p != 0) {
        int v = scroll_menu_poll(g_gtos_quick_arcade_menu, p + 2);
        switch (v) {
        case -2:
            arcade_xa_stop();
            r = 1;
            __asm__("" : "=r"(r) : "0"(r));
            menu_play_sfx(2);
            __asm__ volatile ("#m2");
            break;
        case 0:
            menu_play_sfx(4);
            {
                register char *s __asm__("$4") = g_gtos_arcade_difficulty_screen;
                __asm__("" : "=r"(s) : "0"(s));
                g_gtos_menu_cmd_mode = 0;
                r = 3;
                menu_push_screen(s);
            }
            arcade_set_screen_colors(0);
            __asm__ volatile ("#c0");
            goto set_v;
        case 1:
            menu_play_sfx(4);
            {
                register char *s __asm__("$4") = g_gtos_maker_select_screen;
                __asm__("" : "=r"(s) : "0"(s));
                g_gtos_menu_cmd_mode = 1;
                r = 3;
                menu_push_screen(s);
            }
            arcade_set_screen_colors(1);
            __asm__ volatile ("#c1");
            goto set_v;
        case 2:
            menu_play_sfx(4);
            {
                register char *s __asm__("$4") = g_gtos_2p_machine_select_screen;
                __asm__("" : "=r"(s) : "0"(s));
                g_gtos_menu_cmd_mode = 2;
                r = 3;
                menu_push_screen(s);
            }
            arcade_set_screen_colors(2);
            __asm__ volatile ("#c2");
            goto set_v;
        case 4:
            menu_play_sfx(4);
            g_gtos_mc_bg_tint_mode = 0;
            mc_setup_game_data(1, arcade_xa_poll, arcade_mc_bg_draw);
            r = 3;
            menu_push_screen(g_gtos_mc_screen_desc);
            break;
        case 5:
            g_gtos_mc_bg_tint_mode = 1;
            menu_play_sfx(4);
            mc_setup_game_data(0, arcade_xa_poll, arcade_mc_bg_draw);
            r = 3;
            menu_push_screen(g_gtos_mc_screen_desc);
            break;
        case 3:
            menu_play_sfx(4);
            {
                register char *s __asm__("$4") = (char *)k_gtos_clear_info_screen_desc;
                __asm__("" : "=r"(s) : "0"(s));
                g_gtos_menu_cmd_mode = 6;
                r = 3;
                menu_push_screen(s);
            }
        set_v:
            g_gtos_arcade_exit_action = v;
            break;
        case -1:
            break;
        default:
            menu_play_sfx(6);
            break;
        }
    }
    return r;
}
