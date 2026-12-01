/* Draws splash page 1's tiles into the current splash ordering table. */
extern int g_boot_splash_ot_cur;
void draw_splash_tiles();

void draw_splash_page1(int xy, unsigned int rgb)
{
    draw_splash_tiles(g_boot_splash_ot_cur, xy, 0x7ff40000, 13, rgb);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_prim_buf_idx, 4\n"
    "\t.comm\tg_boot_disp, 256\n"
    "\t.comm\tg_boot_disp_mask_state, 4\n"
);
