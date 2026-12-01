/* Sets the name of one replay in a memory-card replay file's directory. */
#include "replay_file.h"

int crt_strcpy();

void mc_replay_entry_rename(ReplayFileHeader *file, int index, char *name)
{
    ReplayDir *dir = &file->dir;

    crt_strcpy(dir->entries[index].name, name);
}
