struct Fade {
    unsigned short count;
    short step;
    short dir;
    short err_dec;
    short err_inc;
    short err;
};
struct Seq {
    struct Seq *next;
    unsigned short vol;
    unsigned short pad[11];
    struct Fade fade;
};
extern struct {
    void *head;
    unsigned short rate;
    unsigned short vol;
    int unk8;
    struct Fade fade;
} g_gtmain_seq_engine_state;

void seq_fade_start(struct Fade *f, int from, int to, int ms)
{
    int diff = to - from;
    int neg;
    int ticks;
    int step;
    int rem;
    int dir;
    int half;

    if (diff == 0) {
        f->count = 0;
        return;
    }
    if (diff > 0) {
        neg = 0;
    } else {
        neg = 1;
        diff = -diff;
    }
    ticks = (int)(g_gtmain_seq_engine_state.rate * ms) / 1000;
    if (ticks == 0) {
        ticks = 1;
    }
    step = diff / ticks;
    rem = diff % ticks;
    half = ticks >> 1;
    if (rem != 0) {
        dir = 1;
    } else {
        dir = 0;
    }
    if (neg != 0) {
        step = -step;
        dir = -dir;
    }
    f->step = step;
    f->dir = dir;
    f->err_dec = rem;
    f->err_inc = ticks;
    f->err = half;
    f->count = ticks;
}

int seq_fade_tick(struct Fade *f)
{
    int delta;

    if (f->count == 0) {
        return 0;
    }
    f->count--;
    delta = f->step;
    if (f->dir != 0) {
        int e = f->err_dec;
        f->err -= e;
        if (e < 0) {
            delta += f->dir;
            f->err += f->err_inc;
        }
    }
    return delta;
}

void seq_set_volume_fade(struct Seq *seq, unsigned short to, int time)
{
    seq->fade.count = 0;
    seq_fade_start(&seq->fade, seq->vol, to, time);
}

void seq_set_master_fade(unsigned short to, int time)
{
    g_gtmain_seq_engine_state.fade.count = 0;
    seq_fade_start(&g_gtmain_seq_engine_state.fade, g_gtmain_seq_engine_state.vol, to, time);
}
