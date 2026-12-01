/* Replay directory: renames one replay. */
#include "replay_file.h"

void replay_dir_set_name(ReplayFileHeader *file, int slot, char *name);

void replay_dir_rename(ReplayFileHeader *file, char *name, int slot)
{
    replay_dir_set_name(file, slot, name);
}
