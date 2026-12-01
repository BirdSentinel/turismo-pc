/* Replay directory: deletes one replay, freeing its blocks and moving the later entries down. */
#include "replay_file.h"

void mc_replay_entry_set();

void mc_replay_entry_delete(ReplayFileHeader *file, int slot)
{
    int count;
    ReplayDir *dir;
    int block;
    unsigned short blocks;
    int next;

    count = file->dir.count;
    dir = &file->dir;
    if (slot < count) {
        block = dir->entries[slot].first_block;
        blocks = dir->entries[slot].blocks;
        next = dir->fat[block];
        dir->fat[block] = REPLAY_BLOCK_FREE;
        while (next != -1) {
            block = next;
            next = dir->fat[block];
            dir->fat[block] = REPLAY_BLOCK_FREE;
        }
        if (slot < count - 1) {
            int last = count - 1;
            do {
                mc_replay_entry_set(
                    file,
                    slot,
                    dir->entries[slot + 1].first_block,
                    dir->entries[slot + 1].blocks,
                    dir->entries[slot + 1].name,
                    dir->entries[slot + 1].car_id,
                    dir->entries[slot + 1].run_mode,
                    dir->entries[slot + 1].course,
                    dir->entries[slot + 1].time,
                    dir->entries[slot + 1].exec_mode,
                    dir->entries[slot + 1].mode_detail,
                    dir->entries[slot + 1].edc
                );
                slot++;
            } while (slot < last);
        }
        dir->count--;
        dir->used_blocks -= blocks;
    }
}
