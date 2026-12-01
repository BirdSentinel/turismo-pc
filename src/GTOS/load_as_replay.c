/* Loads a replay file's replays into the held slots, both for a 2P battle. */
#include "game_mode.h"
#include "replay.h"

void load_as_replay(char *data, int unused_size)
{
    int size = replay_size((Replay *)data);
    (void)unused_size;
    replay_copy_in(&replays[0], data, size);
    if (((Replay *)data)->mode == GAME_MODE_2P_BATTLE) {
        data += size;
        replay_copy_in(&ghost_replay, data, replay_size((Replay *)data));
    }
}
