/* Unpacks a GT-ZIP packed TIM and loads it into VRAM at the given CLUT and image positions. */
extern char g_boot_gtzip_unpack_buf_data[];
void *gtzip_unpack();
void load_tim();

void load_gtzip_tim(int clut_xy, int image_xy, void *zip)
{
    void *tim;

    tim = gtzip_unpack(g_boot_gtzip_unpack_buf_data, zip);
    load_tim(tim, clut_xy, -1, image_xy, -1, 1);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_cd_com, 4\n"
);
