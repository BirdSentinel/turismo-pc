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
    unsigned char fade[12];
    struct Track trk[16];
};

struct SeqHdr {
    unsigned short vol;
    unsigned short pad;
    int tempo;
    unsigned char *tracks[16];
};

extern struct {
    struct Seq *head;
    unsigned short rate;
    unsigned short vol;
} g_gtmain_seq_engine_state;

void seq_list_remove(struct Seq *p)
{
    struct Seq *prev = 0;
    struct Seq *q = g_gtmain_seq_engine_state.head;
    while (q) {
        if (q == p) {
            if (prev) {
                prev->next = q->next;
            } else {
                g_gtmain_seq_engine_state.head = q->next;
            }
            return;
        }
        prev = q;
        q = q->next;
    }
}

#define READ_DELTA(tr) do { int b = *(tr)->ptr++; (tr)->delta = b; if (b & 0x80) { (tr)->delta &= 0x7f; do { b = *(tr)->ptr; (tr)->delta = (b & 0x7f) + ((tr)->delta << 7); (tr)->ptr++; } while (b & 0x80); } } while (0)

void seq_open(struct Seq *s, struct SeqHdr *hdr, void *inst)
{
    int i;
    struct Track *t;

    seq_list_remove(s);
    s->next = 0;
    s->vol = hdr->vol;
    s->cur_vol = (g_gtmain_seq_engine_state.vol * hdr->vol) >> 14;
    s->inst = inst;
    s->step = 480000000 / (int)g_gtmain_seq_engine_state.rate;
    s->acc = s->step;
    s->tempo = hdr->tempo;
    for (i = 0; i < 16; i++) {
        struct Track *cur = &s->trk[i];
        t = &s->trk[i];
        s->trk[i].ptr = hdr->tracks[i];
        READ_DELTA(t);
        cur->vol = 0x4000;
        cur->cur_vol = s->cur_vol;
        cur->pitch = 0;
        cur->prog = 0;
        cur->pan = 0;
        cur->status = -1;
    }
}
