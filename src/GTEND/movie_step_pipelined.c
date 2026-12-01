/* Advance the movie one frame: hand the previously decoded run-level buffer to the
   MDEC, then decode the next frame for screen position (x, y). */

extern int g_gtend_active_movie_ctx_buf;
void movie_kick_mdec();
int movie_decode_frame_gtend();

static int movie_step_pipelined(int x, int y)
{
    int rec;
    int rl;

    rec = g_gtend_active_movie_ctx_buf;
    rl = *(int *)(rec + 0x40);
    if (rl != 0) {
        movie_kick_mdec(rec, rl);
    }
    return movie_decode_frame_gtend(rec, x, y);
}
