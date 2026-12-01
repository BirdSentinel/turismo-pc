/* Renames a replay in a memory-card replay file, taking the name before the index. */
#include "replay_file.h"

void mc_replay_entry_rename(ReplayFileHeader *file, int index, char *name);

static void mc_replay_rename_slot(ReplayFileHeader *file, char *name, int index)
{
    mc_replay_entry_rename(file, index, name);
}
asm("\t.globl\treplay_dir_rename\nreplay_dir_rename = mc_replay_rename_slot\n");
