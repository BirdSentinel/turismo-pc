/* Draws one splash stage at level and the next at 0x80 - level, or black
   when there is no stage. */
int splash_fill_black();

void splash_crossfade(int (*stage)(), int (*next)(), int level)
{
    int next_level;
    int gray;
    int next_gray;

    next_level = 0x80 - level;
    if (stage != 0) {
        gray = level & 0xff;
        stage(0, gray | gray << 8 | gray << 0x10 | 0x3000000);
    }
    if (next != 0) {
        next_gray = next_level & 0xff;
        next(0, next_gray | next_gray << 8 | next_gray << 0x10 | 0x1000000);
    }
    if (stage == 0) {
        splash_fill_black();
    }
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_disp_vsync_mode, 4\n"
);
