extern char g_gtmain_menu_xa_bgm_active[];
void menu_bgm_stop();
int xa_song_track();
int xa_set_track();

void menu_bgm_play(int song_id)
{
    int v1;
    char v2;
    int v3;

    v1 = (int)g_gtmain_menu_xa_bgm_active;
    v2 = *(char *)v1;
    if (v2 != 0) {
        menu_bgm_stop();
    }
    *(char *)v1 = 1;
    v3 = xa_song_track(song_id);
    xa_set_track(v3, 1);
}
