extern int g_boot_splash_ot_cur;
int add_fullscreen_fill();

int splash_fill_black(void)
{
    return add_fullscreen_fill(g_boot_splash_ot_cur, 0);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_prim_buf_cur, 4\n"
);
