extern unsigned short g_gtmain_car0_finish_place;
void play_xa_track(int, int);

void play_finish_track(void)
{
    unsigned short v1;
    int v2;

    v1 = g_gtmain_car0_finish_place;
    v2 = 0xd;
    if (v1 == 0) {
        v2 = 0xc;
    }
    play_xa_track(v2, 0);
}
