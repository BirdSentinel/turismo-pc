typedef struct {
    int f0;
    short f4;
    short f6;
    int f8;
    int fC;
    short f10;
    short f12;
    short f14;
    short f16;
    short f18;
    short f1A;
    short f1C;
    short f1E;
    short f20;
    short f22;
    short f24;
    short f26;
    short f28;
    short f2A;
    short f2C;
    short f2E;
    short f30;
    short f32;
    short f34;
    short f36;
    short f38;
    short f3A;
    short f3C;
    short f3E;
    short f40;
    short f42;
    short f44;
    short f46;
    short f48;
    short f4A;
    short f4C;
    short f4E;
    short f50;
    short f52;
    unsigned char before_vram_rect_padding[20];
    short f68;
    short f6A;
    short f6C;
    short f6E;
    unsigned char between_vram_rects_padding[12];
    short f7C;
    short f7E;
    short f80;
    short f82;
    unsigned char before_region_padding[8];
    short f8C;
    short f8E;
    short f90;
    short f92;
    char strs[16][24];
} MenuBrowserConfig;

extern MenuBrowserConfig g_gtmenu_browser_config;
int crt_strcpy();
int crt_getenv();

void init_menu_config(void)
{
    g_gtmenu_browser_config.f0 = 2;
    g_gtmenu_browser_config.f4 = 0x801;
    g_gtmenu_browser_config.f8 = 0x4000;
    g_gtmenu_browser_config.f10 = 640;
#ifdef VERSION_EU
    g_gtmenu_browser_config.f12 = 512;
#else
    g_gtmenu_browser_config.f12 = 480;
#endif
    g_gtmenu_browser_config.f14 = 640;
    g_gtmenu_browser_config.f16 = 56;
    g_gtmenu_browser_config.f18 = 10;
    g_gtmenu_browser_config.f1A = 630;
    g_gtmenu_browser_config.f1C = 42;
#ifdef VERSION_EU
    g_gtmenu_browser_config.f1E = 502;
#else
    g_gtmenu_browser_config.f1E = 470;
#endif
    g_gtmenu_browser_config.f20 = 16;
    g_gtmenu_browser_config.f22 = 16;
    g_gtmenu_browser_config.f24 = 3;
    g_gtmenu_browser_config.f26 = 5;
    g_gtmenu_browser_config.f28 = 32;
    g_gtmenu_browser_config.f2A = 32;
    g_gtmenu_browser_config.f2C = 28;
    g_gtmenu_browser_config.f2E = 28;
    g_gtmenu_browser_config.f30 = 24;
    g_gtmenu_browser_config.f32 = 24;
    g_gtmenu_browser_config.f34 = 20;
    g_gtmenu_browser_config.f36 = 20;
    g_gtmenu_browser_config.f38 = 18;
    g_gtmenu_browser_config.f3A = 18;
    g_gtmenu_browser_config.f3C = 4;
    g_gtmenu_browser_config.f3E = 2;
    g_gtmenu_browser_config.f40 = 2;
    g_gtmenu_browser_config.f42 = 2;
    g_gtmenu_browser_config.f44 = 624;
#ifdef VERSION_EU
    g_gtmenu_browser_config.f46 = 480;
#else
    g_gtmenu_browser_config.f46 = 448;
#endif
    g_gtmenu_browser_config.f48 = 984;
    g_gtmenu_browser_config.f4A = 384;
    g_gtmenu_browser_config.f4C = 640;
    g_gtmenu_browser_config.f4E = 480;
    g_gtmenu_browser_config.f50 = 672;
    g_gtmenu_browser_config.f52 = 480;
    g_gtmenu_browser_config.f68 = 640;
    g_gtmenu_browser_config.f6A = 0;
    g_gtmenu_browser_config.f6C = 640;
    g_gtmenu_browser_config.f6E = 481;
    g_gtmenu_browser_config.f7C = 832;
    g_gtmenu_browser_config.f7E = 256;
    g_gtmenu_browser_config.f80 = 640;
    g_gtmenu_browser_config.f82 = 511;
    g_gtmenu_browser_config.f8C = 0;
    g_gtmenu_browser_config.f8E = 50;
    g_gtmenu_browser_config.f90 = 400;
    g_gtmenu_browser_config.f92 = 240;
    crt_strcpy(g_gtmenu_browser_config.strs[0], crt_getenv("menu.cursor"));
    crt_strcpy(g_gtmenu_browser_config.strs[1], crt_getenv("menu.shortcut"));
    crt_strcpy(g_gtmenu_browser_config.strs[2], "bgmap");
    crt_strcpy(g_gtmenu_browser_config.strs[3], "MAP.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[4], "title.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[5], "GAMEMODE.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[6], "MAP.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[7], "HOME.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[8], "H_SAV.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[9], "GTF.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[10], "NAMEENTRY.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[11], "ARCADE");
    crt_strcpy(g_gtmenu_browser_config.strs[12], "vs.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[13], "exit.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[14], "FORWARD.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[15], "BACK.htm");
}
