extern char g_gtmenu_cursor_clip_rects[];
extern void (*g_gtmenu_active_event_handler)(void);
extern void menu_default_event(void);
extern unsigned int g_gtmenu_unlock_flags;
extern unsigned short g_gtmenu_return_entry_mode;
extern unsigned char g_gtmenu_gtos_player_state[];
extern int g_gtmenu_nav_rects_built;
extern int g_gtmenu_nav_rect_count;
extern int g_gtmenu_nav_rects;
extern short g_gtmenu_title_idle_frames;

void crt_memset(void *, int, int);
#ifdef VERSION_US
void gtmenu_load_files(void);
#else
void gtmenu_load_resources(void);
#endif
void init_menu_display(void);
void init_page_layout(void);
void init_input(void);
void page_widgets_reset(void);
void shop_lists_init(void);
void cursor_history_clear(void);
void open_menu_entry_page(int);

void gtmenu_init(void)
{
    register int mode __asm__("$17");
    register unsigned char *base __asm__("$16");

    mode = 4;
    crt_memset(g_gtmenu_cursor_clip_rects, 0, 32);
#ifdef VERSION_US
    gtmenu_load_files();
#else
    gtmenu_load_resources();
#endif
    init_menu_display();
    init_page_layout();
    init_input();
    g_gtmenu_active_event_handler = menu_default_event;
    page_widgets_reset();
    shop_lists_init();
    cursor_history_clear();
    {
        unsigned int mask = 0x10c40037U;
        unsigned int flags;
        __asm__("" : "=r"(mask) : "0"(mask));
        flags = g_gtmenu_unlock_flags;
        __asm__("" : "=r"(flags) : "0"(flags) : "memory");
        base = g_gtmenu_gtos_player_state;
        __asm__("" : "=r"(base) : "0"(base));
        if ((flags & mask) != 0) {
            mode = g_gtmenu_return_entry_mode;
        } else {
            *(unsigned int *)(base + 27624) |= 0x10c40037U;
        }
    }
    g_gtmenu_nav_rects_built = 0;
    g_gtmenu_nav_rect_count = 0;
    g_gtmenu_nav_rects = 0;
    g_gtmenu_title_idle_frames = 0;
    open_menu_entry_page(mode);
}
