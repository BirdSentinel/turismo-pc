#include <sys/types.h>
#include <strings.h>

int image_ext_flags(char *name)
{
    int flags = 0;

    if (strstr(name, ".bs0")) {
        flags = 0x100000;
    } else if (strstr(name, ".bs1")) {
        flags = 0x200000;
    } else if (strstr(name, ".bs2")) {
        flags = 0x400000;
    } else if (strstr(name, ".bs3")) {
        flags = 0x800000;
    } else if (strstr(name, ".slt") && strstr(name, ".f2.")) {
        flags = 0x40000;
    } else if (strstr(name, ".slt")) {
        flags = 0x10000;
    }
    return flags;
}
