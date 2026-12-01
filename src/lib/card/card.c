#include <sys/types.h>
#if SDK_RELEASE >= 410
#include <libapi.h>
#else
#include <kernel.h>
#endif

long _card_clear(long chan)
{
    _new_card();
    return _card_write(chan, 63, NULL);
}
