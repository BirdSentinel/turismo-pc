/* Sequencer: a sequence restarted at the head of the playing list with its volume reapplied to every track. */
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

extern struct {
    struct Seq *head;
    unsigned short rate;
    unsigned short vol;
} g_gtmain_seq_engine_state;

void seq_list_remove(struct Seq *p);

void seq_list_add(struct Seq *s)
{
    s->next = g_gtmain_seq_engine_state.head;
    g_gtmain_seq_engine_state.head = s;
}

void seq_update_volumes(struct Seq *s)
{
    int i;
    int vol;
    struct Track *t;

    vol = (g_gtmain_seq_engine_state.vol * s->vol) >> 14;
    s->cur_vol = vol;
    for (i = 0, t = s->trk; i < 16; i++, t++) {
        t->cur_vol = ((unsigned int)t->vol * vol) >> 14;
    }
}

void seq_play(struct Seq *s)
{
    seq_list_remove(s);
    seq_update_volumes(s);
    seq_list_add(s);
}
