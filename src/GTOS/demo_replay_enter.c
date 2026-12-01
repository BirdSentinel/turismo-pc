extern char g_gtos_arcade_archive_buf[];
int replay_list_build();

int demo_replay_enter(void)
{
    replay_list_build((int)g_gtos_arcade_archive_buf, 0, 3, 0, 0, 0);
    return 0;
}
