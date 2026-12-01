extern signed char g_gtmain_pit_menu_status;
struct MenuScreen {
    int flags;
    char *title;
    int (*update)();
    int (*draw)();
    int (*init)();
    int (*resume)();
    int screen_id;
};
extern struct MenuScreen g_gtmain_pit_screen_desc;
extern struct MenuScreen g_gtmain_tune_file_screen_desc;
extern char g_gtmain_menu_root_ctx[];
extern char g_gtmain_menu_root_screen_desc[];
int printf(const char *, ...);
void race_menu_set_initial_screen(int);
void pit_menu_open(int, int);
void load_pit_menu_assets(void);
void xa_init_stream_sector(void);
void xa_stop(int);
int race_menu_run_loop(void);

#if defined(VERSION_US) || defined(VERSION_EU)
void xa_init_stream_sector_west(void);
#endif
#ifdef VERSION_EU
int race_menu_run_loop_eu(void);
#endif

int pit_menu(int mode)
{
    signed char *st;
    printf("pit menu in\n");
    g_gtmain_pit_menu_status = mode;
    if (mode == 2) {
        race_menu_set_initial_screen((int)&g_gtmain_tune_file_screen_desc);
    } else {
        race_menu_set_initial_screen((int)&g_gtmain_pit_screen_desc);
    }
    pit_menu_open((int)g_gtmain_menu_root_ctx, (int)g_gtmain_menu_root_screen_desc);
    load_pit_menu_assets();
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_init_stream_sector_west();
#else
    xa_init_stream_sector();
#endif
    xa_stop(1);
#ifdef VERSION_EU
    race_menu_run_loop_eu();
#else
    race_menu_run_loop();
#endif
    xa_stop(1);
    st = &g_gtmain_pit_menu_status;
    printf("pit out stat = %d\n", *st);
    return *st;
}
