/* Copies the held replays end to end into a save buffer. */
#include "game_mode.h"
#include "replay.h"

void *crt_memcpy();

void replay_copy_out(char *buf)
{
    Replay *first = &replays[0];
    int size = replay_size(first);
    crt_memcpy(buf, first, size);
    if (replays[0].mode == GAME_MODE_2P_BATTLE) {
        int second_size = replay_size(&replays[1]);
        crt_memcpy(buf + size, &replays[1], second_size);
    }
}
