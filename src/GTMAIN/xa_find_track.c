/* XA streaming: the index of the track called NAME in the XA directory, or -1. */
int music_track_count();
int music_track_name();
int strcmp();

int xa_find_track(char *name)
{
    int count;
    int idx;

    count = music_track_count();
    for (idx = 0; idx < count; idx++) {
        if (strcmp(name, music_track_name(idx)) == 0) {
            return idx;
        }
    }
    return -1;
}
