/* Decodes the next queued movie frame for screen position (x, y) and hands it
   straight to the MDEC. */

extern int g_gtend_active_movie_ctx_buf;
void movie_kick_mdec();
int movie_decode_frame_gtend();

void movie_decode_and_kick(int x, int y)
{
    int rec;
    int rl;

    rec = g_gtend_active_movie_ctx_buf;
    rl = movie_decode_frame_gtend(rec, x, y);
    movie_kick_mdec(rec, rl);
}
