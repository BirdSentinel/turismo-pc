#include "inst_bank.h"
#include "sequence.h"
#include "spu_voice.h"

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
extern int g_gtmenu_spu_driver_ready;
extern int g_gtmenu_seq_driver_ready;
extern struct {
    struct Seq *head;
    unsigned short rate;
    unsigned short vol;
    int unk8;
    struct Fade fade;
    struct SeqSlot slots[25];
} g_gtmenu_seq_engine_state;
extern unsigned short k_gtmenu_spu_volume_table[];

void gtmenu_seq_play_tracks(struct Seq *s);
int gtmenu_seq_fade_step_gtmenu(struct Fade *f);
void gtmenu_seq_update_volume_gtmenu(struct Seq *s);
static void gtmenu_seq_update_slots(void);
void gtmenu_voice_key_off(signed char *h);
void gtmenu_voice_release(signed char *h);
void gtmenu_voice_set_pitch(signed char *h, unsigned short pitch);
void gtmenu_voice_set_volume(signed char *h, struct VolPair *vp);

void gtmenu_seq_tick(void)
{
    struct Seq *s;

    if (g_gtmenu_spu_driver_ready == 0 || g_gtmenu_seq_driver_ready == 0) {
        return;
    }
    for (s = g_gtmenu_seq_engine_state.head; s != 0; s = s->next) {
        s->ticks = 0;
        while (s->acc > 0) {
            s->ticks++;
            s->acc -= s->tempo;
        }
        s->acc += s->step;
        gtmenu_seq_play_tracks(s);
        if (s->fade.count != 0) {
            s->vol += gtmenu_seq_fade_step_gtmenu(&s->fade);
            gtmenu_seq_update_volume_gtmenu(s);
        }
    }
    if (g_gtmenu_seq_engine_state.fade.count != 0) {
        g_gtmenu_seq_engine_state.vol += gtmenu_seq_fade_step_gtmenu(&g_gtmenu_seq_engine_state.fade);
        for (s = g_gtmenu_seq_engine_state.head; s != 0; s = s->next) {
            gtmenu_seq_update_volume_gtmenu(s);
        }
    }
    gtmenu_seq_update_slots();
}

static void gtmenu_seq_update_slots(void)
{
    int i;
    struct SeqSlot *slot;

    for (i = 0, slot = g_gtmenu_seq_engine_state.slots; i < 25; i++, slot++) {
        if (slot->handle < 0) {
            continue;
        }
        if (slot->seq == 0) {
            gtmenu_voice_key_off(&slot->handle);
            gtmenu_voice_release(&slot->handle);
            continue;
        }
        if (slot->gate > 0) {
            slot->gate -= slot->seq->ticks;
            if (slot->gate <= 0) {
                gtmenu_voice_key_off(&slot->handle);
            }
        }
        if (slot->trk->pitch != slot->pitch) {
            struct Sample *smpl = slot->smpl;
            int range = (slot->trk->pitch > 0) ? smpl->bend_up : smpl->bend_down;
            gtmenu_voice_set_pitch(&slot->handle, spu_note_to_pitch((slot->note << 8) + ((int)(range * slot->trk->pitch) >> 5), smpl->base_note));
            slot->pitch = slot->trk->pitch;
        }
        if (slot->trk->cur_vol != slot->vol || slot->trk->pan != slot->pan) {
            struct Prog *prog = slot->prog;
            struct VolPair vp;
            int v1, v2, v;
            int pan;
            v1 = (int)(slot->trk->cur_vol * prog->vol) >> 14;
            v2 = (int)(k_gtmenu_spu_volume_table[slot->vel] * v1) >> 14;
            v = (int)(slot->smpl->vol * v2) >> 14;
            pan = slot->smpl->pan + slot->trk->pan + prog->pan - 128;
            if (pan < 0) {
                pan = 0;
            } else if (pan >= 128) {
                pan = 127;
            }
            spu_pan_volume(&vp, v, pan);
            gtmenu_voice_set_volume(&slot->handle, &vp);
            slot->vol = slot->trk->cur_vol;
            slot->pan = slot->trk->pan;
        }
    }
}
