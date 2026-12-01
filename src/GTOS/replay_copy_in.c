/* Clears a held replay and copies a loaded one into it. */
#include "replay.h"

void crt_memset();
void *crt_memcpy();

void replay_copy_in(Replay *replay, char *src, int size)
{
    crt_memset(replay, 0, sizeof(Replay));
    crt_memcpy(replay, src, size);
}
