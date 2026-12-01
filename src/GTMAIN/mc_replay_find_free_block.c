/* Memory-card replay file: the first free block from block on, -1 when none is. */
#include "replay_file.h"

int mc_replay_find_free_block(ReplayFileHeader *file, int block)
{
    ReplayDir *dir = &file->dir;

    for (; block < 1024; block++) {
        if (dir->fat[block] == REPLAY_BLOCK_FREE) {
            return block;
        }
    }
    return -1;
}
