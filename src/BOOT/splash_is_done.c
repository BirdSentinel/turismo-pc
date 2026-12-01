extern int k_boot_splash_draw_stages[3];
extern int g_boot_splash_stage_idx;
extern int g_boot_splash_frame_timer;

int splash_is_done(void)
{
    if (k_boot_splash_draw_stages[g_boot_splash_stage_idx] == 0 && g_boot_splash_frame_timer >= 34) {
        return 1;
    }
    return 0;
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_cd_read_rem, 4\n"
);
