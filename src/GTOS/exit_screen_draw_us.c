#ifdef VERSION_US
int root_screen_update(void);
int root_screen_draw(void);
int root_screen_enter(void);
int root_screen_return(void);
int exit_screen_update(void);
int exit_screen_draw(void);
int exit_screen_enter(void);
int menu_screen_noop(void);

void *g_gtos_root_screen[7] = {
    (void *)0x200, 0, (void *)root_screen_update, (void *)root_screen_draw, (void *)root_screen_enter, (void *)root_screen_return, 0
};
void *g_gtos_exit_screen[7] = {
    (void *)0x200, 0, (void *)exit_screen_update, (void *)exit_screen_draw, (void *)exit_screen_enter, (void *)menu_screen_noop, 0
};
asm(
    "\t.globl\tg_gtos_root_screen_western\ng_gtos_root_screen_western = g_gtos_root_screen\n"
    "\t.globl\tg_gtos_title_tile_map_eu_or_exit_us\ng_gtos_title_tile_map_eu_or_exit_us = g_gtos_exit_screen\n"
);

int exit_screen_draw(void)
{
    return 0;
}
#endif
