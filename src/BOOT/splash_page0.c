/* Draws splash page 0's tiles into the current splash ordering table. */
extern int g_boot_splash_ot_cur;
void draw_splash_tiles();

void draw_splash_page0(int xy, unsigned int rgb)
{
    draw_splash_tiles(g_boot_splash_ot_cur, xy, 0x7fe80000, 10, rgb);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_prim_buf_end, 4\n"
    "\t.comm\t_boot_comm_pad_800762B4, 4\n"
    "\t.comm\tg_boot_prim_buf_base, 8\n"
);
