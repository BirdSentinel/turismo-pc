#include "sequence.h"
#include "voice.h"

struct VolPair {
    short l;
    short r;
};

extern int g_gtos_seq_initialized;
extern unsigned short k_gtos_seq_velocity_vol_table[];

static void seq_update_slots(void);
void gtos_voice_key_off(signed char *h);
void gtos_voice_release(signed char *h);
void gtos_voice_set_pitch(signed char *h, unsigned short pitch);
void pan_volume(struct VolPair *vp, int vol, int pan);
void gtos_voice_set_volume(signed char *h, struct VolPair *vp);

void seq_tick(void)
{
    struct GtosSequence *s;

    if (gtos_sound_initialized == 0 || g_gtos_seq_initialized == 0) {
        return;
    }
    for (s = g_gtos_sequencer.head; s != 0; s = s->next) {
        s->ticks = 0;
        while (s->acc > 0) {
            s->ticks++;
            s->acc -= s->tempo;
        }
        s->acc += s->step;
        seq_play_tracks(s);
        if (s->fade.count != 0) {
            s->vol += seq_fade_step(&s->fade);
            seq_update_volume(s);
        }
    }
    if (g_gtos_sequencer.fade.count != 0) {
        g_gtos_sequencer.vol += seq_fade_step(&g_gtos_sequencer.fade);
        for (s = g_gtos_sequencer.head; s != 0; s = s->next) {
            seq_update_volume(s);
        }
    }
    seq_update_slots();
}

static void seq_update_slots(void)
{
    int i;
    struct GtosSeqSlot *slot;

    for (i = 0, slot = g_gtos_sequencer.slots; i < 25; i++, slot++) {
        if (slot->handle < 0) {
            continue;
        }
        if (slot->seq == 0) {
            gtos_voice_key_off(&slot->handle);
            gtos_voice_release(&slot->handle);
            continue;
        }
        if (slot->gate > 0) {
            slot->gate -= slot->seq->ticks;
            if (slot->gate <= 0) {
                gtos_voice_key_off(&slot->handle);
            }
        }
        if (slot->trk->pitch != slot->pitch) {
            struct Sample *smpl = slot->smpl;
            int range = (slot->trk->pitch > 0) ? smpl->bend_up : smpl->bend_down;
            gtos_voice_set_pitch(&slot->handle, note_to_spu_pitch((slot->note << 8) + ((int)(range * slot->trk->pitch) >> 5), smpl->base_note));
            slot->pitch = slot->trk->pitch;
        }
        if (slot->trk->cur_vol != slot->vol || slot->trk->pan != slot->pan) {
            struct Prog *prog = slot->prog;
            struct VolPair vp;
            int v1, v2, v;
            int pan;
            v1 = (int)(slot->trk->cur_vol * prog->vol) >> 14;
            v2 = (int)(k_gtos_seq_velocity_vol_table[slot->vel] * v1) >> 14;
            v = (int)(slot->smpl->vol * v2) >> 14;
            pan = slot->smpl->pan + slot->trk->pan + prog->pan - 128;
            if (pan < 0) {
                pan = 0;
            } else if (pan >= 128) {
                pan = 127;
            }
            pan_volume(&vp, v, pan);
            gtos_voice_set_volume(&slot->handle, &vp);
            slot->vol = slot->trk->cur_vol;
            slot->pan = slot->trk->pan;
        }
    }
}
