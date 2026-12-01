extern char g_gtmain_mc_replay_block_map[];
int mc_build_replay_list();

int demo_replay_init(void)
{
    mc_build_replay_list((int)g_gtmain_mc_replay_block_map, 0, 3, 0, 0, 0);
    return 0;
}
