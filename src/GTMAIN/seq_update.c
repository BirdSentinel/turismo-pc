#include "sound_driver.h"
#include "inst_bank.h"
#include "sequencer.h"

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
    unsigned short cur_vol;
    int tempo;
    int acc;
    int step;
    int ticks;
    void *inst;
    struct Fade fade;
};
struct Track {
    unsigned char *ptr;
    int delta;
    unsigned short vol;
    unsigned short cur_vol;
    short pitch;
    short after_pitch_padding;
    unsigned char pan;
};
extern int sound_initialized;
extern int seq_initialized;
extern struct {
    struct Seq *head;
    unsigned short rate;
    unsigned short vol;
    int unk8;
    struct Fade fade;
    struct SeqSlot slots[25];
} g_gtmain_seq_engine_state;
extern unsigned short k_gtmain_seq_velocity_vol_tbl[];

void seq_step_tracks(struct Seq *seq);
int seq_fade_tick(struct Fade *f);
void seq_update_volumes(struct Seq *s);
static void seq_update_voices(void);
void voice_key_off(signed char *h);
void voice_release(signed char *h);
void voice_set_pitch(signed char *h, unsigned short pitch);

void seq_update(void)
{
    struct Seq *s;

    if (sound_initialized == 0 || seq_initialized == 0) {
        return;
    }
    for (s = g_gtmain_seq_engine_state.head; s != 0; s = s->next) {
        s->ticks = 0;
        while (s->acc > 0) {
            s->ticks++;
            s->acc -= s->tempo;
        }
        s->acc += s->step;
        seq_step_tracks(s);
        if (s->fade.count != 0) {
            s->vol += seq_fade_tick(&s->fade);
            seq_update_volumes(s);
        }
    }
    if (g_gtmain_seq_engine_state.fade.count != 0) {
        g_gtmain_seq_engine_state.vol += seq_fade_tick(&g_gtmain_seq_engine_state.fade);
        for (s = g_gtmain_seq_engine_state.head; s != 0; s = s->next) {
            seq_update_volumes(s);
        }
    }
    seq_update_voices();
}

static void seq_update_voices(void)
{
    int i;
    struct SeqSlot *slot;

    for (i = 0, slot = g_gtmain_seq_engine_state.slots; i < 25; i++, slot++) {
        if (slot->handle < 0) {
            continue;
        }
        if (slot->seq == 0) {
            voice_key_off(&slot->handle);
            voice_release(&slot->handle);
            continue;
        }
        if (slot->gate > 0) {
            slot->gate -= slot->seq->ticks;
            if (slot->gate <= 0) {
                voice_key_off(&slot->handle);
            }
        }
        if (slot->trk->pitch != slot->pitch) {
            struct Sample *smpl = slot->smpl;
            int range = (slot->trk->pitch > 0) ? smpl->bend_up : smpl->bend_down;
            voice_set_pitch(&slot->handle, voice_note_to_pitch((slot->note << 8) + ((int)(range * slot->trk->pitch) >> 5), smpl->base_note));
            slot->pitch = slot->trk->pitch;
        }
        if (slot->trk->cur_vol != slot->vol || slot->trk->pan != slot->pan) {
            struct Prog *prog = slot->prog;
            struct VolPair vp;
            int v1, v2, v;
            int pan;
            v1 = (int)(slot->trk->cur_vol * prog->vol) >> 14;
            v2 = (int)(k_gtmain_seq_velocity_vol_tbl[slot->vel] * v1) >> 14;
            v = (int)(slot->smpl->vol * v2) >> 14;
            pan = slot->smpl->pan + slot->trk->pan + prog->pan - 128;
            if (pan < 0) {
                pan = 0;
            } else if (pan >= 128) {
                pan = 127;
            }
            voice_pan_volume(&vp, v, pan);
            voice_set_volume(&slot->handle, &vp);
            slot->vol = slot->trk->cur_vol;
            slot->pan = slot->trk->pan;
        }
    }
}
