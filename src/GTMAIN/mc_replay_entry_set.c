/* Replay directory in the memory-card buffer: fills in the entry for one slot. */
#include "replay_file.h"

int crt_strcpy();

void mc_replay_entry_set(char *card_buf, int slot, int first_block, int blocks, char *name, int car_id, int run_mode,
                         int course, int time, int exec_mode, int mode_detail, int edc)
{
    char *dir = card_buf + 512;
    int off = slot * 52;
    ReplayDirEntry *entry = (ReplayDirEntry *)(dir + off + 8);

    entry->first_block = first_block;
    entry->blocks = blocks;
    entry->car_id = car_id;
    entry->run_mode = run_mode;
    entry->course = course;
    entry->time = time;
    entry->exec_mode = exec_mode;
    entry->mode_detail = mode_detail;
    entry->edc = edc;
    crt_strcpy(dir + (off + 8), name);
}
