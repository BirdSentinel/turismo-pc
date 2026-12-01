#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

int fade_frame = 0;

static RECT g_gtos_screen_clear_rect = { 0, 0, 640, 480 };
RECT g_gtos_movie_disp_rects[4] = {
    { 0, 0, 320, 240 },
    { 0, 240, 320, 240 },
    { 480, 0, 320, 240 },
    { 480, 240, 320, 240 },
};
short g_gtos_movie_decode_vram_xy[4][2] = {
    { 0, 0 },
    { 0, 240 },
    { 320, 0 },
    { 320, 240 },
};
extern int g_gtos_fade_ot_ptr;
int add_draw_mode();
void add_rect_f4();

void fade_draw(void)
{
    int v1;

    v1 = add_draw_mode(g_gtos_fade_ot_ptr, 0x40);
    add_rect_f4(v1, (int)&g_gtos_screen_clear_rect, 0x2101010);
}

void fade_count(void)
{
    fade_frame += 1;
}
