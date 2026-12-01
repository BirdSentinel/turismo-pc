#include "xa_stream.h"

void xa_set_cd_volume_shift(int);
void xa_pause(void)
{
    xa_set_cd_volume_shift(7);
    CdControlF(CdlPause, 0);
}
