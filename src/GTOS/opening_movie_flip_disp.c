#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
extern char g_gtos_intro_dispenvs[][20];
extern short g_gtos_intro_disp_idx;
extern short g_gtos_intro_flip_pending;
extern short g_gtos_intro_vsync_ticks;
void disp_set_mask(int);

void opening_movie_flip_disp(void)
{
    PutDispEnv((DISPENV *)g_gtos_intro_dispenvs[g_gtos_intro_disp_idx]);
    disp_set_mask(1);
    g_gtos_intro_disp_idx++;
    if (g_gtos_intro_disp_idx == 4) {
        g_gtos_intro_disp_idx = 0;
    }
    g_gtos_intro_flip_pending = 0;
    g_gtos_intro_vsync_ticks = 0;
}
