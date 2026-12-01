#include <sys/types.h>
#include <libetc.h>

static long _etc_vmode = MODE_NTSC;

long SetVideoMode(long mode)
{
    long old = _etc_vmode;

    _etc_vmode = mode;
    return old;
}

long GetVideoMode(void)
{
    return _etc_vmode;
}
