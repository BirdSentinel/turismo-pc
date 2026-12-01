#include <sys/types.h>
#include <stdio.h>
extern int g_gtos_arcade_xa_active;
int music_track_from_id();
int xa_set_track();

void arcade_xa_start(void)
{
    int v1;

    *(char *)&g_gtos_arcade_xa_active = 1;
    v1 = music_track_from_id(0x17);
    xa_set_track(v1, 1);
    printf((int)"set xa\n");
}
