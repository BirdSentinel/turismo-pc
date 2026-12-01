extern int g_gtos_mdec_work_ptr;
void mdec_slice_reset();
void mdec_slice_step();
int movie_sector_cb();
void movie_ring_clear();
void movie_ring_reset();
void xa_stream_set_mode(int);
void xa_stream_set_filter(int, int);
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_set_loop(int);
#else
void xa_set_loop_jp(int);
#endif
void xa_stream_set_range(int, int, int);
int xa_set_sector_cb();
int DecDCToutCallback();

void movie_dct_out_callback(void)
{
    int rec = g_gtos_mdec_work_ptr;

    mdec_slice_step(rec + 0x1c, rec);
}

void movie_init(int rec, int is24)
{
    movie_ring_clear(rec);
    mdec_slice_reset(rec + 0x1c);
    *(char *)(rec + 0x25) = is24;
    g_gtos_mdec_work_ptr = rec;
}

void movie_set_ring(int count, int ring)
{
    int rec = g_gtos_mdec_work_ptr;

    *(short *)(rec + 0xa) = count;
    *(int *)(rec + 0xc) = ring;
}

void movie_set_rl_buffers(int buf0, int buf1)
{
    int rec = g_gtos_mdec_work_ptr;

    *(int *)(rec + 0x38) = buf0;
    *(int *)(rec + 0x3c) = buf1;
}

void movie_set_slice_buffers(int buf0, int buf1)
{
    int rec = g_gtos_mdec_work_ptr;

    *(int *)(rec + 0x2c) = buf0;
    *(int *)(rec + 0x30) = buf1;
}

void movie_set_sectors(int first, int count)
{
    int start = first;

    xa_stream_set_mode(0x80);
    xa_stream_set_filter(1, 7);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_set_loop(0);
#else
    xa_set_loop_jp(0);
#endif
    first += count;
    xa_stream_set_range(start, first - 1, -2);
}

void movie_start(void)
{
    int *rec;

    xa_set_sector_cb(movie_sector_cb);
    DecDCToutCallback(movie_dct_out_callback);
    rec = (int *)g_gtos_mdec_work_ptr;
    movie_ring_reset(rec);
    rec[0x10] = 0;
}
