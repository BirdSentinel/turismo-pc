typedef struct {
    signed char used;
    signed char page;
    short u;
    short v;
    short w;
    short h;
    short pad;
    int uvclut;
} PitSprite;

typedef struct {
    int f0, f4, f8, fc;
} NumberSprite;

struct TuneSpriteEntry {
    int f0;
    int f4;
    int f8;
    int fc;
};

extern NumberSprite g_gtmain_frontend_icon_sprites[];
extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];
extern PitSprite g_gtos_tune_tab_icon_sprs[];
extern struct TuneSpriteEntry g_gtmain_tune_diagram_sprites[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern short g_gtmain_pit_font_clut_a;
extern int g_gtmain_pit_font_clut_b;
#else
typedef struct {
    char pad[61];
    unsigned char lang;
} LangCfg;

extern char g_gtmain_runtime_lang_cfg[];
extern char g_gtmain_pitmenu_locale_text_bank[];
extern int g_gtmain_eu_language_index;
unsigned char g_pitmenu_lang_uv[4][5][2] = {
    { { 0x00, 0x00 }, { 0x70, 0x00 }, { 0x00, 0x10 }, { 0x00, 0x20 }, { 0x90, 0x10 } },
    { { 0x90, 0x20 }, { 0x00, 0x30 }, { 0x70, 0x30 }, { 0x00, 0x40 }, { 0x90, 0x40 } },
    { { 0x00, 0x50 }, { 0x70, 0x50 }, { 0x00, 0x60 }, { 0x00, 0x70 }, { 0x90, 0x60 } },
    { { 0x90, 0x70 }, { 0x00, 0x80 }, { 0x70, 0x80 }, { 0x00, 0x90 }, { 0x90, 0x90 } },
};
#endif
extern char g_gtmain_car_staging_buf_1[];
extern char g_gtmain_race_prim_pool_0[];
int cd_load_file_retry(int, int, int, int);
void cd_set_drive_mode(unsigned char);
void tim_upload_image();
int pack_decompress_entry(int, int, int, int);
int crt_getenv(int);

void load_pit_menu_assets(void)
{
    int i;
    int n;
    int row;
    unsigned short clut;
    int x;
    int y;
    int h;
    unsigned short h2;
    int j;

#if defined(VERSION_US) || defined(VERSION_EU)
    enum { tim_offset = 0x6000 };
#else
    enum { tim_offset = 0 };
#endif

    n = 0;
    cd_set_drive_mode(0x80);
    i = 0;
    j = 0;
    h = cd_load_file_retry(crt_getenv((int)"pitmenu.file"), (int)g_gtmain_race_prim_pool_0, 0, 0);
    do {
        if (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page >= 16) {
            x = (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page - 16) << 6;
            y = 256;
        } else {
            x = ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page << 6;
            y = 0;
        }
        x += ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u / 4;
        y += ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v;
        if (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].used) {
            row = n;
            clut = n << 6 | 0x20;
            n++;
        } else {
            row = 23;
            clut = 0x20;
        }
        ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].uvclut = (unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u | (unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v << 8 | clut << 16;
        pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
        i++;
        tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, -1, x | y << 16, -1, 0);
        j++;
    } while (i < 17);
    row = n;
    clut = n << 6 | 0x20;
    n++;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, -1, 0x214, -1, 0);
    i++;
    for (j = 0; j < 11; j++) {
        ((PitSprite *)g_gtmain_tuning_digit_and_cursor_sprites)[j].uvclut = (unsigned char)((PitSprite *)g_gtmain_tuning_digit_and_cursor_sprites)[j].u | (unsigned char)((PitSprite *)g_gtmain_tuning_digit_and_cursor_sprites)[j].v << 8 | clut << 16;
    }
    row = n;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, 0x70010, 0x380218, -1, 0);
    j = 0;
    h2 = (row + 5) << 6 | 0x20;
    do {
        clut = (n + j) << 6 | 0x20;
        g_gtos_tune_tab_icon_sprs[j * 2].uvclut = (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2].u | (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2].v << 8 | clut << 16;
        clut = h2;
        g_gtos_tune_tab_icon_sprs[j * 2 + 1].uvclut = (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2 + 1].u | (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2 + 1].v << 8 | clut << 16;
        j++;
    } while (j < 5);
    i++;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    n += 6;
    row = n++;
    g_gtmain_pit_font_clut_a = row << 6 | 0x20;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, -1, 0x780200, -1, 0);
    i++;
    row = n;
    *(short *)&g_gtmain_pit_font_clut_b = row << 6 | 0x20;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, -1, 0x240, -1, 0);
    i++;
#endif
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x1f001c0, -1, 0x10001c0, -1, 0);
    i++;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x1f00200, -1, 0x1000200, -1, 0);
#if defined(VERSION_US) || defined(VERSION_EU)
    i++;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x1000240, -1, 0x1000240, -1, 0);
    i++;
#else
    pack_decompress_entry(h, i + 1, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x1000240, -1, 0x1000240, -1, 0);
#endif
    for (j = 0; j < 30; j++) {
        clut = (0x1ff - ((PitSprite *)g_gtmain_tune_diagram_sprites)[j].used) << 6 | 0x24;
        ((PitSprite *)g_gtmain_tune_diagram_sprites)[j].uvclut = (unsigned char)((PitSprite *)g_gtmain_tune_diagram_sprites)[j].u | (unsigned char)((PitSprite *)g_gtmain_tune_diagram_sprites)[j].v << 8 | clut << 16;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x00f00240, -1, 0x240, -1, 0);
    if (*(unsigned char *)&g_gtmain_eu_language_index >= 2) {
        for (j = 0; j < 5; j++) {
            LangCfg *cfg;
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page = 9;
            cfg = (LangCfg *)g_gtmain_runtime_lang_cfg;
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u = g_pitmenu_lang_uv[cfg->lang - 2][j][0];
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v = g_pitmenu_lang_uv[cfg->lang - 2][j][1];
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].uvclut = (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].uvclut & 0xffff0000) | ((unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u | ((unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v << 8));
        }
    }
    pack_decompress_entry(h, *(unsigned char *)&g_gtmain_eu_language_index + 24, (int)g_gtmain_pitmenu_locale_text_bank, 0);
#endif
}
