/* Music: the index of the track whose key is name; -1 when none has it. */
int music_track_count();
int music_track_key();
int strcmp();

int music_track_index(char *name)
{
    int count;
    int i;

    count = music_track_count();
    for (i = 0; i < count; i++) {
        if (strcmp(name, music_track_key(i)) == 0) {
            return i;
        }
    }
    return -1;
}
