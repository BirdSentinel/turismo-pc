/* Menu start-up: making a menu current, giving it its first screen, and running the menu loop. */

extern int g_gtos_active_menu_ctx;
int ot_pool_insert();
void player_pad_init();

static void menu_activate(int menu)
{
    *(int *)(menu + 0xa8) = 0;
    *(int *)(menu + 0xac) = 0x1001;
    ot_pool_insert(menu + 0xa0);
    player_pad_init(menu + 2);
    player_pad_init(menu + 0x4c);
    *(char *)(menu + 0x101) = 0;
    *(char *)(menu + 0x103) = 0;
    g_gtos_active_menu_ctx = menu;
}

int invoke_callback();

void menu_first_screen(int menu, int screen)
{
    invoke_callback(*(int *)(screen + 0x10));
    *(char *)(menu + 0x112) = 1;
    *(short *)(menu + 0x10a) = 0x140;
    *(short *)(menu + 0x10c) = 0xf0;
    *(short *)(menu + 0x10e) = 0x1b;
    *(char *)(menu + 0x100) = 0;
    *(int *)(menu + 0xc0) = screen;
    *(short *)(menu + 0x110) = 0xc;
}

extern char g_gtos_menu_stack_depth;
extern short g_gtos_menu_viewport_w;
extern short g_gtos_menu_viewport_h;
extern short g_gtos_menu_grid_cols;
extern short g_gtos_menu_grid_rows;
extern char g_gtos_menu_bg_scroll_flag;

static void menu_first_screen_compact(int menu, int screen)
{
    invoke_callback(*(int *)(screen + 0x10));
    g_gtos_menu_stack_depth = 0;
    *(int *)(menu + 0xc0) = screen;
    g_gtos_menu_viewport_w = 0x140;
    g_gtos_menu_viewport_h = 0xd0;
    g_gtos_menu_grid_cols = 0x14;
    g_gtos_menu_bg_scroll_flag = 0;
    g_gtos_menu_grid_rows = 0xd;
}

void menu_init();
int frame_loop_exec();

extern char g_gtos_menu_xa_bgm_active;
extern char g_gtos_menu_ctx_storage[];

int menu_run(void)
{
    int loop[10];

    g_gtos_menu_xa_bgm_active = 0;
    menu_init((int)loop);
    menu_activate((int)g_gtos_menu_ctx_storage);
    return -(frame_loop_exec((int)loop) == 2);
}
