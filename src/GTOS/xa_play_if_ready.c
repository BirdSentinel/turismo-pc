extern int xa_track_start;
int xa_stream_start();

int xa_play_if_ready(void)
{
    int v1;

    v1 = xa_track_start;
    if (v1 != 0) {
        v1 = xa_stream_start();
    }
    return v1;
}
