#include <sys/types.h>
#include <stdio.h>
void arcade_xa_start();

int arcade_level_return(void)
{
    printf((int)"level ret ok\n");
    arcade_xa_start();
    return 0;
}
