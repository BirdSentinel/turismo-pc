struct Track {
    unsigned char *ptr;
    int delta;
    unsigned short vol;
    unsigned short cur_vol;
    short pitch;
    short after_pitch_padding;
    unsigned char pan;
    unsigned char prog;
    signed char sp;
    unsigned char before_loops_padding;
    unsigned char *loop_ptr[4];
    unsigned char loop_cnt[4];
};
struct Seq {
    struct Seq *next;
    unsigned short vol;
    unsigned short cur_vol;
    int tempo;
    int acc;
    int step;
    unsigned int ticks;
    void *inst;
    unsigned char fade[12];
    struct Track trk[16];
};
extern unsigned short k_gtmenu_spu_volume_table[];

void gtmenu_seq_note_on(struct Seq *seq, struct Track *trk, int note, int vel, int dur);

void gtmenu_seq_play_tracks(struct Seq *seq)
{
    int i;
    struct Track *trk;

    for (i = 0, trk = seq->trk; i < 16; i++, trk++) {
        unsigned char *p = trk->ptr;
        if (p == 0) {
            continue;
        }
        trk->delta -= seq->ticks;
        while (trk->delta <= 0) {
            int cmd = *p++;
            if (cmd & 0x80) {
                int vel = p[0];
                int dur = p[1];
                p += 2;
                if (dur & 0x80) {
                    int b;
                    dur &= 0x7f;
                    do {
                        b = *p;
                        dur = (b & 0x7f) + (dur << 7);
                        p++;
                    } while (b & 0x80);
                }
                gtmenu_seq_note_on(seq, trk, cmd & 0x7f, vel, dur + seq->ticks + trk->delta);
            } else if (cmd & 0x40) {
                trk->pitch = (((cmd & 0x3f) << 8) | *p++) - 8192;
            } else if (cmd & 0x20) {
                int sp = trk->sp + 1;
                trk->loop_cnt[sp] = (cmd & 0x1f) + 1;
                trk->loop_ptr[sp] = p;
                trk->sp = sp;
            } else {
                switch (cmd) {
                case 0:
                    p = 0;
                    goto done_trk;
                case 1:
                    cmd = trk->sp + 1;
                    trk->loop_cnt[cmd] = *p++;
                    trk->loop_ptr[cmd] = p;
                    trk->sp = cmd;
                    break;
                case 2:
                    if (trk->loop_cnt[trk->sp] != 0) {
                        if (trk->loop_cnt[trk->sp] != 255) {
                            trk->loop_cnt[trk->sp] = trk->loop_cnt[trk->sp] - 1;
                        }
                        p = trk->loop_ptr[trk->sp];
                    } else {
                        trk->sp--;
                    }
                    break;
                case 3:
                    trk->prog = *p++;
                    break;
                case 4:
                    trk->vol = k_gtmenu_spu_volume_table[*p++];
                    trk->cur_vol = (seq->cur_vol * trk->vol) >> 14;
                    break;
                case 5:
                    trk->pan = *p++;
                    break;
                case 6:
                    seq->tempo = (p[0] << 16) | (p[1] << 8) | p[2];
                    p += 3;
                    break;
                }
            }
            cmd = *p++;
            if (cmd & 0x80) {
                int b;
                cmd &= 0x7f;
                do {
                    b = *p;
                    cmd = (b & 0x7f) + (cmd << 7);
                    p++;
                } while (b & 0x80);
            }
            trk->delta += cmd;
        }
done_trk:
        trk->ptr = p;
    }
}
