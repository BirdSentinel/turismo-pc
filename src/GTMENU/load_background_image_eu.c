#ifdef VERSION_EU
/* Loads a background TIM into VRAM and draws it 16 lines lower than the other builds do. */
extern int g_gtmenu_eu_bg_redraw_flag;
int menu_img_load();
void load_background_tim();
void draw_background_tiles();
int heap_free();

int load_and_draw_background_tim_eu(int name, int clut_xy, int img_xy)
{
    int v1;
    int v2;
    int tim;

    v1 = clut_xy & 0xffff | (unsigned int)clut_xy >> 0x10 << 0x10;
    v2 = img_xy & 0xffff | (unsigned int)img_xy >> 0x10 << 0x10;
    tim = menu_img_load(name);
    load_background_tim(tim, v1, v2);
    heap_free(tim);
    *(char *)&g_gtmenu_eu_bg_redraw_flag = 0;
    draw_background_tiles(0, 0x10);
    return 0;
}
#endif
