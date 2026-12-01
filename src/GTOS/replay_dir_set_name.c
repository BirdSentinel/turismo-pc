/* Replay directory: sets one replay's name. */
#include "replay_file.h"

char *crt_strcpy();

void replay_dir_set_name(ReplayFileHeader *file, int slot, char *name)
{
    ReplayDir *dir = &file->dir;

    crt_strcpy(dir->entries[slot].name, name);
}
