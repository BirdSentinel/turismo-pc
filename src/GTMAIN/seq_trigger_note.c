#include "sound_driver.h"
#include "inst_bank.h"
#include "sequencer.h"

struct Track {
    unsigned char *ptr;
    int delta;
    unsigned short vol;
    unsigned short cur_vol;
    short pitch;
    short after_pitch_padding;
    unsigned char pan;
    unsigned char prog;
};
struct Seq {
    struct Seq *next;
    unsigned short vol;
    unsigned short cur_vol;
    int tempo;
    int acc;
    int step;
    unsigned int ticks;
    struct InstBank *inst;
};
extern struct {
    struct Seq *head;
    unsigned short rate;
    unsigned short vol;
    unsigned char next_slot;
    unsigned char pad[15];
    struct SeqSlot slots[25];
} g_gtmain_seq_engine_state;
extern unsigned short k_gtmain_seq_velocity_vol_tbl[];


void seq_trigger_note(struct Seq *seq, struct Track *trk, int note, int vel, int dur)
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
    base_vol = (int)(k_gtmain_seq_velocity_vol_tbl[vel] * v) >> 14;
    base_pan = trk->pan + prog->pan;
    for (i = 0; i < (int)prog->count; i++) {
        struct Sample *smpl = &inst->samples[prog->samples[i]];
        if (note >= (int)smpl->min_note && note <= (int)smpl->max_note) {
            int idx = g_gtmain_seq_engine_state.next_slot;
            int cnt = 0;
            struct SeqSlot *slot = &g_gtmain_seq_engine_state.slots[idx];
            do {
                idx++;
                slot++;
                if (idx == 25) {
                    idx = 0;
                    slot = g_gtmain_seq_engine_state.slots;
                }
                cnt++;
                if (slot->handle < 0) {
                    struct VoiceDesc vp;
                    int vol = (int)(smpl->vol * base_vol) >> 14;
                    int pitch_note = note << 8;
                    int pan = smpl->pan + base_pan - 128;
                    int bend = trk->pitch;
                    g_gtmain_seq_engine_state.next_slot = idx;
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
                    vp.length = smpl->adsr1;
                    vp.rev = smpl->rev;
                    if (bend != 0) {
                        int range = (bend > 0) ? smpl->bend_up : smpl->bend_down;
                        pitch_note += (int)(bend * range) >> 5;
                    }
                    vp.pitch = voice_note_to_pitch(pitch_note, smpl->base_note);
                    voice_pan_volume(&vp.vol, vol, pan);
                    voice_play(&slot->handle, &vp);
                    break;
                }
            } while (cnt != 25);
        }
    }
}
