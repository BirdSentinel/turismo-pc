#ifdef VERSION_US
#include <sys/types.h>
#include <stdio.h>
int mc_setup_auto_load();

int auto_load_enter(void)
{
    mc_setup_auto_load();
    printf((int)"init auto load.\n");
    return 0;
}
#endif
