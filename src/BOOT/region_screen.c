#if defined(VERSION_US) || defined(VERSION_EU)
short vram_clear_rect[4] = { 0, 0, 640, 512 };
#endif
#if defined(VERSION_EU)
/* Shows an EU-only screen for 150 frames while gtos.exe loads, then clears VRAM. */
#include "cd_load.h"

extern char k_boot_splash_eu_warning_gtzip[];
void load_gtzip_tim();
void disp_set_mode();
void disp_set_mask();
void disp_apply_envs();
void DrawSync();
void ClearImage();
void VSync();

void show_region_screen(void)
{
    int i;

    disp_set_mode(37);
    VSync(0);
    disp_set_mask(0);
    load_gtzip_tim(-1, 0, k_boot_splash_eu_warning_gtzip);
    load_gtzip_tim(-1, 0x01000000, k_boot_splash_eu_warning_gtzip);
    VSync(0);
    disp_apply_envs();
    disp_set_mask(1);
    for (i = 0; i < 150; i++) {
        cd_load_poll();
        VSync(0);
    }
    for (i = 0; i < 3; i++) {
        cd_load_poll();
        ClearImage(vram_clear_rect, 0, 0, 0);
        DrawSync(0);
        VSync(0);
    }
}
#elif defined(VERSION_US)
void show_region_screen(void)
{
    int unused[4]; /* kept: this unused local gives the routine its 16-byte stack frame */
}
#endif
