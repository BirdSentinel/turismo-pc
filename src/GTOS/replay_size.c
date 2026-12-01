#include "replay.h"

int replay_size(Replay *replay)
{
    return replay->length + 0x356 & -4;
}
