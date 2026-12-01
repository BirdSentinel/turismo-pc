#include "cd_load.h"

void draw_splash_page0();
void draw_splash_page1();
int k_boot_splash_draw_stages[3] = { (int)draw_splash_page0, (int)draw_splash_page1, 0 };
int g_boot_splash_stage_idx = 0;
int g_boot_splash_frame_timer = 0;

void splash_update(void)
{
    cd_load_poll();
    switch (++g_boot_splash_frame_timer) {
    case 30:
        g_boot_splash_stage_idx++;
        break;
    case 150:
        g_boot_splash_frame_timer = 0;
        break;
    }
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_cd_sector_buf, 2048\n"
    "\t.comm\tg_boot_cd_dir_path_buf, 124\n"
);
