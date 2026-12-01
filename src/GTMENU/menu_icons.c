typedef struct {
    short x;
    short y;
} MenuIconCoord;

static int g_gtmenu_sys_icon_brightness = 7;

#if defined(VERSION_US) || defined(VERSION_EU)
MenuIconCoord g_gtmenu_sys_icon_clut_coords[26] = {
    { 656, 493 }, { 656, 494 }, { 656, 495 }, { 656, 480 },
    { 656, 481 }, { 656, 482 }, { 656, 483 }, { 656, 484 },
    { 656, 485 }, { 656, 486 }, { 656, 487 }, { 656, 488 },
    { 656, 489 }, { 656, 490 }, { 656, 491 }, { 656, 492 },
    { 656, 498 }, { 656, 499 }, { 640, 480 }, { 640, 482 },
    { 640, 483 }, { 640, 484 }, { 640, 485 }, { 640, 510 },
    { 656, 496 }, { 656, 497 },
};
MenuIconCoord g_gtmenu_sys_icon_tex_coords[26] = {
    { 1012, 256 }, { 1012, 288 }, { 1012, 320 }, { 960, 416 },
    { 960, 432 }, { 960, 448 }, { 992, 256 }, { 992, 280 },
    { 992, 304 }, { 992, 328 }, { 992, 352 }, { 1002, 256 },
    { 1002, 280 }, { 1002, 304 }, { 1002, 328 }, { 1002, 352 },
    { 992, 376 }, { 1002, 376 }, { 984, 384 }, { 960, 384 },
    { 968, 384 }, { 976, 384 }, { 960, 256 }, { 1012, 352 },
    { 832, 0 }, { 855, 0 },
};
MenuIconCoord k_gtmenu_sys_icon_sizes[26] = {
    { 48, 32 }, { 48, 32 }, { 48, 32 }, { 88, 16 },
    { 88, 16 }, { 88, 16 }, { 40, 24 }, { 40, 24 },
    { 40, 24 }, { 40, 24 }, { 40, 24 }, { 40, 24 },
    { 40, 24 }, { 40, 24 }, { 40, 24 }, { 40, 24 },
    { 40, 24 }, { 40, 24 }, { 32, 32 }, { 32, 32 },
    { 32, 32 }, { 32, 32 }, { 128, 128 }, { 28, 12 },
    { 92, 92 }, { 92, 92 },
};
asm("\t.globl\tg_gtmenu_pulse_sprite_clut_x\ng_gtmenu_pulse_sprite_clut_x = g_gtmenu_sys_icon_clut_coords + 0x48\n"
    "\t.globl\tg_gtmenu_pulse_sprite_clut_y\ng_gtmenu_pulse_sprite_clut_y = g_gtmenu_sys_icon_clut_coords + 0x4a\n"
    "\t.globl\tg_gtmenu_pulse_sprite_tex_x\ng_gtmenu_pulse_sprite_tex_x = g_gtmenu_sys_icon_tex_coords + 0x48\n"
    "\t.globl\tg_gtmenu_pulse_sprite_tex_y\ng_gtmenu_pulse_sprite_tex_y = g_gtmenu_sys_icon_tex_coords + 0x4a\n"
    "\t.globl\tk_gtmenu_pulse_icon_width\nk_gtmenu_pulse_icon_width = k_gtmenu_sys_icon_sizes + 0x48\n"
    "\t.globl\tk_gtmenu_pulse_icon_height\nk_gtmenu_pulse_icon_height = k_gtmenu_sys_icon_sizes + 0x4a\n");
#else
MenuIconCoord g_gtmenu_sys_icon_clut_coords[24] = {
    { 656, 493 }, { 656, 494 }, { 656, 495 }, { 656, 480 },
    { 656, 481 }, { 656, 482 }, { 656, 483 }, { 656, 484 },
    { 656, 485 }, { 656, 486 }, { 656, 487 }, { 656, 488 },
    { 656, 489 }, { 656, 490 }, { 656, 491 }, { 656, 492 },
    { 640, 480 }, { 640, 482 }, { 640, 483 }, { 640, 484 },
    { 640, 485 }, { 640, 510 }, { 656, 496 }, { 656, 497 },
};
MenuIconCoord g_gtmenu_sys_icon_tex_coords[24] = {
    { 1012, 256 }, { 1012, 288 }, { 1012, 320 }, { 960, 416 },
    { 960, 432 }, { 960, 448 }, { 992, 256 }, { 992, 280 },
    { 992, 304 }, { 992, 328 }, { 992, 352 }, { 1002, 256 },
    { 1002, 280 }, { 1002, 304 }, { 1002, 328 }, { 1002, 352 },
    { 984, 384 }, { 960, 384 }, { 968, 384 }, { 976, 384 },
    { 960, 256 }, { 1012, 352 }, { 832, 0 }, { 855, 0 },
};
MenuIconCoord k_gtmenu_sys_icon_sizes[24] = {
    { 48, 32 }, { 48, 32 }, { 48, 32 }, { 88, 16 },
    { 88, 16 }, { 88, 16 }, { 40, 24 }, { 40, 24 },
    { 40, 24 }, { 40, 24 }, { 40, 24 }, { 40, 24 },
    { 40, 24 }, { 40, 24 }, { 40, 24 }, { 40, 24 },
    { 32, 32 }, { 32, 32 }, { 32, 32 }, { 32, 32 },
    { 128, 128 }, { 28, 12 }, { 92, 92 }, { 92, 92 },
};
asm("\t.globl\tg_gtmenu_pulse_sprite_clut_x\ng_gtmenu_pulse_sprite_clut_x = g_gtmenu_sys_icon_clut_coords + 0x40\n"
    "\t.globl\tg_gtmenu_pulse_sprite_clut_y\ng_gtmenu_pulse_sprite_clut_y = g_gtmenu_sys_icon_clut_coords + 0x42\n"
    "\t.globl\tg_gtmenu_pulse_sprite_tex_x\ng_gtmenu_pulse_sprite_tex_x = g_gtmenu_sys_icon_tex_coords + 0x40\n"
    "\t.globl\tg_gtmenu_pulse_sprite_tex_y\ng_gtmenu_pulse_sprite_tex_y = g_gtmenu_sys_icon_tex_coords + 0x42\n"
    "\t.globl\tk_gtmenu_pulse_icon_width\nk_gtmenu_pulse_icon_width = k_gtmenu_sys_icon_sizes + 0x40\n"
    "\t.globl\tk_gtmenu_pulse_icon_height\nk_gtmenu_pulse_icon_height = k_gtmenu_sys_icon_sizes + 0x42\n");
#endif
int menu_img_load();
void upload_tim_image();
void heap_free();

void load_menu_icons(void)
{
    char *p = (char *)menu_img_load("system.tim");
    char *buf;
    int i;

    __asm__ ("" : : "r"(p));
    buf = p;
#if defined(VERSION_US) || defined(VERSION_EU)
    for (i = 0; i < 27; i++) {
#else
    for (i = 0; i < 25; i++) {
#endif
        char *cur = p;
        int sz = *(int *)(p + 8);
        MenuIconCoord pt1 = g_gtmenu_sys_icon_clut_coords[i];
        MenuIconCoord pt2 = g_gtmenu_sys_icon_tex_coords[i];

        p += 8;
        p += sz;
        upload_tim_image(cur, pt1.x | (pt1.y << 16), -1, pt2.x | (pt2.y << 16), -1, 0);
        p += *(int *)p;
    }
    heap_free(buf);
}

extern int g_gtmenu_sys_icon_brightness;
extern MenuIconCoord g_gtmenu_sys_icon_clut_coords[];
extern MenuIconCoord g_gtmenu_sys_icon_tex_coords[];
extern MenuIconCoord k_gtmenu_sys_icon_sizes[];
void *emit_tpage_prim();
void *emit_sprt_prim();

void draw_menu_icon(int ot, int x, int y, int icon)
{
    int xy, mode, shade, clut, wh, uv, brightness, u, v;
    int intensity, paletteRow, height, textureX;

    xy = (unsigned short)x | (y << 16);
    shade = 1280;
    intensity = g_gtmenu_sys_icon_brightness;
    mode = 31;
    shade = intensity * shade;
    shade = (shade / 100) & 255;
    wh = (unsigned short)k_gtmenu_sys_icon_sizes[icon].x;
    clut = g_gtmenu_sys_icon_clut_coords[icon].x >> 4;
    paletteRow = (unsigned short)g_gtmenu_sys_icon_clut_coords[icon].y << 6;
    v = *(unsigned char *)&g_gtmenu_sys_icon_tex_coords[icon].y;
    height = k_gtmenu_sys_icon_sizes[icon].y;
    wh |= height << 16;
    clut = (clut | paletteRow) << 16;
    textureX = g_gtmenu_sys_icon_tex_coords[icon].x;
    u = ((textureX - 960) << 2) & 255;
    uv = (u | (v << 8)) | clut;
#if defined(VERSION_US) || defined(VERSION_EU)
    if ((unsigned)(icon - 24) < 3)
#else
    if ((unsigned)(icon - 22) < 3)
#endif
        mode = 13;
    brightness = shade & 255;
    emit_sprt_prim(ot, xy, uv, wh,
                  brightness | (brightness << 8) | (brightness << 16) | 0x1000000);
    emit_tpage_prim(ot, mode | 0x240);
}
