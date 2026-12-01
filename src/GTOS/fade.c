struct OtNode {
    struct OtNode *prev;
    struct OtNode *next;
    int prio;
    int len;
    int *ot[2];
    int *cur;
};
extern struct OtNode g_gtos_fade_ot_node;
extern char g_gtos_ot_double_buf[];
extern char g_gtos_gpu_pkt_pool0[];
extern char g_gtos_gpu_pkt_pool1[];
void fade_draw(void);
void fade_count(void);
int fade_done(void);
int fade_vsync(void);
void ot_init_and_clear();
void prim_buf_init();
void disp_init_mode();
void disp_set_vsync();
void disp_set_bg_color(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3);
int ot_pool_insert();
int frame_loop_exec();
int crt_memset();

void fade_to_black(void)
{
    int loop[10];

    ot_init_and_clear(g_gtos_ot_double_buf, g_gtos_ot_double_buf + 0x5000, 0x1400);
    prim_buf_init(g_gtos_gpu_pkt_pool0, g_gtos_gpu_pkt_pool1, 0x10000);
#ifdef VERSION_US
    disp_init_mode(6);
#elif defined(VERSION_EU)
    disp_init_mode(6 | 0x20);
#else
    disp_init_mode(5);
#endif
    disp_set_vsync(1);
    disp_set_bg_color(0, 0, 0, 0);
    crt_memset(loop, 0, sizeof(loop));
    loop[4] = (int)fade_draw;
    loop[2] = (int)fade_count;
    loop[3] = (int)fade_done;
    loop[7] = (int)fade_vsync;
    g_gtos_fade_ot_node.prio = 0;
    g_gtos_fade_ot_node.len = 0x20;
    ot_pool_insert(&g_gtos_fade_ot_node);
    frame_loop_exec(loop);
}
