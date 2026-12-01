#include "sequence.h"

struct Fade {
    unsigned short count;
    short step;
    short dir;
    short err_dec;
    short err_inc;
    short err;
};

struct Track {
    unsigned char *ptr;
    int delta;
    unsigned short vol;
    unsigned short cur_vol;
    short pitch;
    short after_pitch_padding;
    unsigned char prog;
    unsigned char pan;
    signed char status;
    unsigned char pad[21];
};

struct Seq {
    struct Seq *next;
    unsigned short vol;
    unsigned short cur_vol;
    int tempo;
    int acc;
    int step;
    int ticks;
    void *inst;
    struct Fade fade;
    struct Track trk[16];
};


extern struct {
    struct Seq *head;
    unsigned short rate;
    unsigned short vol;
    int unk8;
    struct Fade fade;
} g_gtmenu_seq_engine_state;

void seq_unlink(struct Seq *p)
{
    struct Seq *prev = 0;
    struct Seq *q = g_gtmenu_seq_engine_state.head;
    while (q) {
        if (q == p) {
            if (prev) {
                prev->next = q->next;
            } else {
                g_gtmenu_seq_engine_state.head = q->next;
            }
            return;
        }
        prev = q;
        q = q->next;
    }
}

#define READ_DELTA(tr) do { int b = *(tr)->ptr++; (tr)->delta = b; if (b & 0x80) { (tr)->delta &= 0x7f; do { b = *(tr)->ptr; (tr)->delta = (b & 0x7f) + ((tr)->delta << 7); (tr)->ptr++; } while (b & 0x80); } } while (0)

void gtmenu_seq_init_gtmenu(struct Seq *s, struct SeqHdr *hdr, void *inst)
{
    int i;
    struct Track *t;

    seq_unlink(s);
    s->next = 0;
    s->vol = hdr->vol;
    s->cur_vol = (g_gtmenu_seq_engine_state.vol * hdr->vol) >> 14;
    s->inst = inst;
    s->step = 480000000 / (int)g_gtmenu_seq_engine_state.rate;
    s->acc = s->step;
    s->tempo = hdr->tempo;
    for (i = 0; i < 16; i++) {
        struct Track *cur = &s->trk[i];
        t = &s->trk[i];
        s->trk[i].ptr = (unsigned char *)hdr->tracks[i];
        READ_DELTA(t);
        cur->vol = 0x4000;
        cur->cur_vol = s->cur_vol;
        cur->pitch = 0;
        cur->prog = 0;
        cur->pan = 0;
        cur->status = -1;
    }
}

void gtmenu_seq_link_gtmenu(struct Seq *s)
{
    s->next = g_gtmenu_seq_engine_state.head;
    g_gtmenu_seq_engine_state.head = s;
}

void gtmenu_seq_update_volume_gtmenu(struct Seq *s)
{
    int i;
    int v;
    struct Track *t;

    v = (g_gtmenu_seq_engine_state.vol * s->vol) >> 14;
    s->cur_vol = v;
    for (i = 0, t = s->trk; i < 16; i++, t++) {
        t->cur_vol = ((unsigned int)t->vol * v) >> 14;
    }
}

void gtmenu_seq_start_gtmenu(struct Seq *s)
{
    seq_unlink(s);
    gtmenu_seq_update_volume_gtmenu(s);
    gtmenu_seq_link_gtmenu(s);
}

void gtmenu_seq_fade_init_gtmenu(struct Fade *f, int from, int to, int ms)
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
    ticks = (int)(g_gtmenu_seq_engine_state.rate * ms) / 1000;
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

int gtmenu_seq_fade_step_gtmenu(struct Fade *f)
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

void gtmenu_seq_fade_volume_gtmenu(struct Seq *seq, unsigned short to, int time)
{
    seq->fade.count = 0;
    gtmenu_seq_fade_init_gtmenu(&seq->fade, seq->vol, to, time);
}

void gtmenu_seq_fade_master_volume_gtmenu(unsigned short to, int time)
{
    g_gtmenu_seq_engine_state.fade.count = 0;
    gtmenu_seq_fade_init_gtmenu(&g_gtmenu_seq_engine_state.fade, g_gtmenu_seq_engine_state.vol, to, time);
}
