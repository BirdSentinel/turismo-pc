#include "sequence.h"
#include "voice.h"

struct VolPair {
    short l;
    short r;
};
struct VoiceParam {
    struct VolPair vol;
    unsigned short pitch;
    unsigned short ssa;
    unsigned int adsr;
    unsigned short adsr1;
    unsigned char prio;
    unsigned char rev;
};
extern unsigned short k_gtos_seq_velocity_vol_table[];

void pan_volume(struct VolPair *vp, int vol, int pan);
void gtos_voice_play(signed char *h, struct VoiceParam *vp);

void seq_note_on(struct GtosSequence *seq, struct GtosSeqTrack *trk, int note, int vel, int dur)
{
    struct InstBank *inst;
    struct Prog *prog;
    int v;
    int base_vol;
    int base_pan;
    int i;

    inst = seq->inst;
    prog = inst->progs[trk->prog];
    v = (int)(trk->cur_vol * prog->vol) >> 14;
    base_vol = (int)(k_gtos_seq_velocity_vol_table[vel] * v) >> 14;
    base_pan = trk->pan + prog->pan;
    for (i = 0; i < (int)prog->count; i++) {
        struct Sample *smpl = &inst->samples[prog->samples[i]];
        if (note >= (int)smpl->min_note && note <= (int)smpl->max_note) {
            int idx = g_gtos_sequencer.next_slot;
            int cnt = 0;
            struct GtosSeqSlot *slot = &g_gtos_sequencer.slots[idx];
            do {
                idx++;
                slot++;
                if (idx == 25) {
                    idx = 0;
                    slot = g_gtos_sequencer.slots;
                }
                cnt++;
                if (slot->handle < 0) {
                    struct VoiceParam vp;
                    int vol = (int)(smpl->vol * base_vol) >> 14;
                    int pitch_note = note << 8;
                    int pan = smpl->pan + base_pan - 128;
                    int bend = trk->pitch;
                    g_gtos_sequencer.next_slot = idx;
                    if (pan < 0) {
                        pan = 0;
                    } else if (pan >= 128) {
                        pan = 127;
                    }
                    slot->seq = seq;
                    slot->trk = trk;
                    slot->prog = prog;
                    slot->smpl = smpl;
                    slot->gate = dur + seq->ticks;
                    slot->pitch = bend;
                    slot->note = note;
                    slot->vel = vel;
                    slot->vol = trk->cur_vol;
                    slot->pan = trk->pan;
                    vp.adsr = smpl->adsr2_and_len;
                    vp.ssa = smpl->spu_off;
                    vp.prio = smpl->prio;
                    vp.adsr1 = smpl->adsr1;
                    vp.rev = smpl->rev;
                    if (bend != 0) {
                        int range = (bend > 0) ? smpl->bend_up : smpl->bend_down;
                        pitch_note += (int)(bend * range) >> 5;
                    }
                    vp.pitch = note_to_spu_pitch(pitch_note, smpl->base_note);
                    pan_volume(&vp.vol, vol, pan);
                    gtos_voice_play(&slot->handle, &vp);
                    break;
                }
            } while (cnt != 25);
        }
    }
}
