/* Loads a background TIM from menu_img.arc into VRAM and redraws the
   background tiles. */
#ifndef VERSION_EU
extern int g_gtmenu_bg_redraw_flag;
int menu_img_load();
void load_background_tim();
void draw_background_tiles();
int heap_free();

int load_and_draw_background_tim(int name, int clut_xy, int img_xy)
{
    int clut_pos;
    int img_pos;
    int tim;

    clut_pos = clut_xy & 0xffff | (unsigned int)clut_xy >> 0x10 << 0x10;
    img_pos = img_xy & 0xffff | (unsigned int)img_xy >> 0x10 << 0x10;
    tim = menu_img_load(name);
    load_background_tim(tim, clut_pos, img_pos);
    heap_free(tim);
    *(char *)&g_gtmenu_bg_redraw_flag = 0;
    draw_background_tiles(0, 0);
    return 0;
}
#endif
