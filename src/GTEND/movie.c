extern int g_gtend_active_movie_ctx_buf;
void mdec_slice_init();
void mdec_slice_next();
int movie_cd_ready_hook();
void movie_ring_init();
int movie_ring_start();
void xa_set_cd_mode(int);
void xa_set_filter(int, int);
void xa_set_loop(int);
void xa_set_sector_range(int, int, int);
int cd_set_ready_hook();
int DecDCToutCallback();

void movie_dct_out_callback(void)
{
    int rec = g_gtend_active_movie_ctx_buf;

    mdec_slice_next(rec + 0x1c, rec);
}

void movie_init(int rec, int is24)
{
    movie_ring_init(rec);
    mdec_slice_init(rec + 0x1c);
    *(char *)(rec + 0x25) = is24;
    g_gtend_active_movie_ctx_buf = rec;
}

void movie_set_ring(int count, int ring)
{
    int rec = g_gtend_active_movie_ctx_buf;

    *(short *)(rec + 0xa) = count;
    *(int *)(rec + 0xc) = ring;
}

void movie_set_rl_buffers(int buf0, int buf1)
{
    int rec = g_gtend_active_movie_ctx_buf;

    *(int *)(rec + 0x38) = buf0;
    *(int *)(rec + 0x3c) = buf1;
}

void movie_set_slice_buffers(int buf0, int buf1)
{
    int rec = g_gtend_active_movie_ctx_buf;

    *(int *)(rec + 0x2c) = buf0;
    *(int *)(rec + 0x30) = buf1;
}

void movie_set_sectors(int first, int count)
{
    xa_set_cd_mode(0x80);
    xa_set_filter(1, 7);
    xa_set_loop(0);
    xa_set_sector_range(first, first + count - 1, -2);
}

void movie_start(void)
{
    int *rec;

    cd_set_ready_hook(movie_cd_ready_hook);
    DecDCToutCallback(movie_dct_out_callback);
    rec = (int *)g_gtend_active_movie_ctx_buf;
    movie_ring_start(rec);
    rec[0x10] = 0;
}
