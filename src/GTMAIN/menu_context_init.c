/* Menu runner: makes a menu context current, registering its ordering table with the OT pool and resetting both pads. */
extern int g_gtmain_menu_runner_ptr;
int ot_register();
void player_pad_init_gtmain();

void menu_context_init_gtmain(int menu)
{
    *(int *)(menu + 0xa8) = 0;
    *(int *)(menu + 0xac) = 0x1001;
    ot_register(menu + 0xa0);
    player_pad_init_gtmain(menu + 2);
    player_pad_init_gtmain(menu + 0x4c);
    *(char *)(menu + 0x101) = 0;
    *(char *)(menu + 0x103) = 0;
    g_gtmain_menu_runner_ptr = menu;
}
