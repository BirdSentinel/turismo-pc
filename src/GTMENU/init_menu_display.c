typedef struct {
    unsigned short f0;
    unsigned short f2;
    int f4;
} MenuGfxPoolConfig;

extern MenuGfxPoolConfig g_gtmenu_gfx_pool_config;
extern char g_gtmenu_disp_draw0_isbg[];
void load_menu_fonts(int);
void pulse_box_reset(void);
#if defined(VERSION_US)
void pulse_box_reset_us(void);
#elif defined(VERSION_EU)
void pulse_box_reset_eu(void);
#else
void page_pulse_reset(void);
#endif
void upload_kanji_vram(void);
void init_menu_ot_pools(int, int);
void disp_set_video_mode(int);
void disp_reset_and_apply(void);
int SetDispMask(int);
void DrawSync(int);
void ClearImage(short *, int, int, int);

void init_menu_display(void)
{
    short rect[4];
    char *p;

    rect[1] = 0;
    rect[0] = 0;
    rect[2] = 640;
    SetDispMask(0);
#if defined(VERSION_US)
    disp_set_video_mode(14);
#elif defined(VERSION_EU)
    disp_set_video_mode(47);
#else
    disp_set_video_mode(13);
#endif
#ifdef VERSION_EU
    rect[3] = 512;
#else
    rect[3] = 480;
#endif
    __asm__ volatile ("" ::: "memory");
    p = g_gtmenu_disp_draw0_isbg;
    __asm__ ("" : "=r"(p) : "0"(p));
    p[92] = 0;
    p[0] = 0;
    disp_reset_and_apply();
    DrawSync(0);
    ClearImage(rect, 0, 0, 0);
    DrawSync(0);
    init_menu_ot_pools(g_gtmenu_gfx_pool_config.f0, g_gtmenu_gfx_pool_config.f4);
    upload_kanji_vram();
    load_menu_fonts(14);
#if defined(VERSION_US)
    pulse_box_reset_us();
    pulse_box_reset();
#elif defined(VERSION_EU)
    pulse_box_reset_eu();
    pulse_box_reset();
#else
    pulse_box_reset();
    page_pulse_reset();
#endif
}
