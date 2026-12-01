/* Loads a page background: an archive's CLUT and six tiles into VRAM, then sets the background texture. */
extern int k_gtmenu_bg_tile_x_offsets;
extern int k_gtmenu_bg_tile_y_offsets;
extern int k_gtmenu_bg_tile_widths;
extern int k_gtmenu_bg_tile_heights;
extern char g_gtmenu_bg_tex_state[];
extern char g_gtmenu_bg_tex_rect[];
int menu_img_load();
void load_archive_image();
int heap_free();
int crt_memset();

int load_background_image(int name, int clut_xy, int img_xy)
{
    int archive;
    int img_x;
    int img_y;
    int clut_x;
    int clut_y;
    int i;
    int next;
    int off;
    int mode;
    int word;
    char *r, *tex;

    archive = menu_img_load(name);
    img_x = img_xy & 0xffff;
    img_y = (unsigned int)img_xy >> 0x10;
    clut_x = clut_xy & 0xffff;
    clut_y = (unsigned int)clut_xy >> 0x10;
    load_archive_image(archive, 0, clut_x, clut_y, 0x10, 1);
    for (i = 0; i < 6; i = next) {
        next = i + 1;
        off = i * 4;
        load_archive_image(archive, next, img_x + *(short *)((int)&k_gtmenu_bg_tile_x_offsets + off), img_y + *(short *)((int)&k_gtmenu_bg_tile_y_offsets + off), *(short *)((int)&k_gtmenu_bg_tile_widths + off), *(short *)((int)&k_gtmenu_bg_tile_heights + off));
    }
    heap_free(archive);
    crt_memset((int)g_gtmenu_bg_tex_state, 0, 0x14);
    r = g_gtmenu_bg_tex_rect;
    *(short *)(r + 8) = 0xc0;
    *(short *)(r + 10) = 0x1e0;
    mode = *(int *)r;
    *(short *)(r + 4) = img_x;
    *(short *)(r + 6) = img_y;
    *(int *)r = mode & -8 | 8;
    clut_xy = clut_x;
    if (clut_xy < 0) {
        clut_xy += 0xf;
    }
    tex = g_gtmenu_bg_tex_state;
    word = *(int *)tex;
    *(char *)(tex + 17) = 1;
    *(short *)(tex + 18) = 2;
    *(int *)tex = (((((word & -64 | clut_xy >> 4 & 0x3f) & 0xffff803f | (clut_y & 0x1ff) << 6) & 0xfff0ffff | (img_x >> 6 & 0xf) << 0x10) & 0xffefffff | (img_y >> 8 & 1) << 0x14) & 0xff9fffff | 0x200000) & 0xfe7fffff;
    return 0;
}
