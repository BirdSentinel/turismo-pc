#include <sys/types.h>
#include <stdio.h>
extern int g_gtos_arcade_xa_active;
void cd_pause();

void arcade_xa_stop(void)
{
    *(char *)&g_gtos_arcade_xa_active = 0;
    cd_pause(0);
    printf((int)"stop xa\n");
}
