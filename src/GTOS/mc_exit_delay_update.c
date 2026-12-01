extern char g_gtos_replay_exit_timer[];
#ifdef VERSION_EU
int mc_exit_delay_draw_eu(void);
#elif defined(VERSION_US)
int get_part_count();
#else
int mc_exit_delay_draw_jp();
#endif
int mc_exit_delay_enter(void);
int menu_screen_noop(void);

static int mc_exit_delay_update(void)
{
    int remaining_frames;

    remaining_frames = *(unsigned short *)g_gtos_replay_exit_timer - 0x1;
    *(short *)g_gtos_replay_exit_timer = remaining_frames;
    return 0 - (unsigned char)(remaining_frames << 0x10 < 1) & 7;
}

void *k_gtos_replay_launch_screen_desc[7] = {
    (void *)0x200,
    (void *)0,
    (void *)mc_exit_delay_update,
#ifdef VERSION_EU
    (void *)mc_exit_delay_draw_eu,
#elif defined(VERSION_US)
    (void *)get_part_count,
#else
    (void *)mc_exit_delay_draw_jp,
#endif
    (void *)mc_exit_delay_enter,
    (void *)menu_screen_noop,
    (void *)0,
};
#if !defined(VERSION_US) && !defined(VERSION_EU)
static struct {
    unsigned char pad0;
    unsigned char tpage;
    unsigned char pad2[6];
    unsigned int wh;
    unsigned int uv;
} s_frontend_tile_icons_jp[12] = {
    { 1, 23, { 0, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0000u },
    { 1, 23, { 80, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0050u },
    { 1, 23, { 160, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c00a0u },
    { 1, 23, { 0, 0, 80, 0, 0, 0 }, 0x00500050u, 0x7c1c5000u },
    { 1, 23, { 80, 0, 80, 0, 0, 0 }, 0x00500050u, 0x7c1c5050u },
    { 1, 23, { 160, 0, 80, 0, 0, 0 }, 0x00500050u, 0x7c1c50a0u },
    { 1, 23, { 0, 0, 160, 0, 0, 0 }, 0x00500050u, 0x7c1ca000u },
    { 1, 23, { 80, 0, 160, 0, 0, 0 }, 0x00500050u, 0x7c1ca050u },
    { 1, 23, { 160, 0, 160, 0, 0, 0 }, 0x00500050u, 0x7c1ca0a0u },
    { 1, 24, { 0, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0000u },
    { 1, 24, { 80, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0050u },
    { 1, 24, { 160, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c00a0u },
};
#endif
