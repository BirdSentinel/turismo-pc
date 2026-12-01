/* Loads a replay file's first replay into the ghost (player 2) slot. */
#include "replay.h"

void on_ghost_loaded_noop(void);

void load_as_ghost(char *data, int unused_size)
{
    int size;

    (void)unused_size;
    size = replay_size((Replay *)data);
    replay_copy_in(&ghost_replay, data, size);
    on_ghost_loaded_noop();
}
