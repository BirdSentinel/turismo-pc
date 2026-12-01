extern char g_gtos_menu_xa_bgm_active_eu[];
void shell_xa_stop();
int music_track_from_id();
int xa_set_track();

void shell_xa_play(int track_id)
{
    int v1;
    char v2;
    int v3;

    v1 = (int)g_gtos_menu_xa_bgm_active_eu;
    v2 = *(char *)v1;
    if (v2 != 0) {
        shell_xa_stop();
    }
    *(char *)v1 = 1;
    v3 = music_track_from_id(track_id);
    xa_set_track(v3, 1);
}

extern int g_gtos_option_xa_active;
void cd_pause();

void shell_xa_stop(void)
{
    *(char *)&g_gtos_option_xa_active = 0;
    cd_pause(1);
}
