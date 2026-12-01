#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

static RECT k_boot_fullscreen_rect = { 0, 0, 640, 480 };
int add_fill_quad();

int add_fullscreen_fill(void *ot, int color)
{
    return add_fill_quad(ot, &k_boot_fullscreen_rect, color);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_cd_result, 4\n"
    "\t.comm\t_boot_comm_pad_800762A4, 4\n"
);
