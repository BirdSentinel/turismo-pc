/* Shows the boot splash screens while gtos.exe loads. */
#include "player_pad.h"

struct QNode {
    int prev;
    int next;
    int prio;
    int count;
};

extern int g_boot_splash_stage_idx;
extern int g_boot_splash_frame_timer;
extern unsigned int k_boot_splash_main_gtzip[];
extern unsigned int k_boot_splash_sub_gtzip[];
extern KeyRepeat g_boot_key_repeat_default;
extern struct QNode g_boot_splash_ot_node;
extern char g_boot_prim_buf_0[0x8000];
extern char g_boot_prim_buf_1[0x8000];
extern char g_boot_ot_buf[0x100];
void load_gtzip_tim();
void splash_draw();
void splash_update();
void splash_is_done();
int splash_vsync();
void ot_init();
void prim_buf_init();
void disp_set_mode();
void disp_set_vsync();
void disp_set_bg_color();
int boot_ot_insert();
void boot_frame_loop_run();
void crt_memset();
#if defined(VERSION_US) || defined(VERSION_EU)
void show_region_screen();
#endif
#if defined(VERSION_EU)
void disp_set_mask();
void VSync();
#endif

void show_boot_splash(void)
{
    int ctx[10];

    g_boot_key_repeat_default.delay = 30;
    g_boot_key_repeat_default.repeat = 10;
    ot_init(g_boot_ot_buf, g_boot_ot_buf + 128, 32);
    prim_buf_init(g_boot_prim_buf_0, g_boot_prim_buf_1, 0x8000);
#if defined(VERSION_US)
    show_region_screen();
    disp_set_mode(6);
#elif defined(VERSION_EU)
    show_region_screen();
    disp_set_mode(38);
#else
    disp_set_mode(5);
#endif
    crt_memset(ctx, 0, 40);
    ctx[4] = (int)splash_draw;
    ctx[2] = (int)splash_update;
    ctx[3] = (int)splash_is_done;
    ctx[7] = (int)splash_vsync;
    disp_set_vsync(1);
    disp_set_bg_color(0, 0, 0, 0);
    g_boot_splash_ot_node.prio = 0;
    g_boot_splash_ot_node.count = 32;
    boot_ot_insert(&g_boot_splash_ot_node);
#if defined(VERSION_EU)
    VSync(0);
    disp_set_mask(0);
    VSync(2);
#endif
    load_gtzip_tim(0x01ff0280, 640, k_boot_splash_sub_gtzip);
    load_gtzip_tim(0x01ff0340, 832, k_boot_splash_main_gtzip);
    g_boot_splash_frame_timer = 0;
    g_boot_splash_stage_idx = 0;
    boot_frame_loop_run(ctx);
}

asm(
    "\t.comm\tg_boot_cd_read_dst, 4\n"
);
