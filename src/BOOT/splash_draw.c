static int k_boot_splash_stage_sentinel[1] = { 0 };
extern int g_boot_splash_stage_idx;
extern int g_boot_splash_frame_timer;
void splash_crossfade();

void splash_draw(void)
{
    int a = g_boot_splash_frame_timer;
    int alpha;
    int idx;

    if (a >= 30) {
        a = 0;
    } else {
        a = (a << 7) / 30;
    }
    alpha = 128 - a;
    idx = g_boot_splash_stage_idx;
    splash_crossfade(k_boot_splash_stage_sentinel[idx], k_boot_splash_stage_sentinel[idx + 1], alpha);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_ot_pool_state, 20\n"
    "\t.comm\tg_boot_cd_toc_entries, 208\n"
);
