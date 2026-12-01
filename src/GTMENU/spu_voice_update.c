#include "spu_voice.h"

/* producer: ps1-lift */
extern int g_gtmenu_spu_driver_ready;
void spu_update_voices_gtmenu(void);

void spu_tick_voices(void)
{
    if (g_gtmenu_spu_driver_ready != 0) {
        spu_update_voices_gtmenu();
    }
}

struct SpuVoiceReg {
    unsigned short vol_l;
    unsigned short vol_r;
    unsigned short pitch;
    unsigned short ssa;
    unsigned short adsr1;
    unsigned short adsr2;
    unsigned short envx;
    unsigned short rpt;
};
struct SpuRegs {
    struct SpuVoiceReg v[24];
    unsigned short mvol_l;
    unsigned short mvol_r;
    unsigned short rvol_l;
    unsigned short rvol_r;
    unsigned short kon_lo;
    unsigned short kon_hi;
    unsigned short koff_lo;
    unsigned short koff_hi;
    unsigned short pmon_lo;
    unsigned short pmon_hi;
    unsigned short non_lo;
    unsigned short non_hi;
    unsigned short eon_lo;
    unsigned short eon_hi;
};
extern int g_gtmenu_spu_tick_counter;
extern unsigned char g_gtmenu_spu_reverb_dirty;

void spu_update_voices_gtmenu(void)
{
    struct SpuRegs *spu;
    struct Voice *v;
    unsigned int dirty_mask;
    unsigned int koff_mask;
    unsigned int kon_mask;
    unsigned int bit;
    int i;

    g_gtmenu_spu_tick_counter++;
    spu = (struct SpuRegs *)0x1f801c00;
    dirty_mask = 0;
    koff_mask = 0;
    kon_mask = 0;
    v = g_gtmenu_spu_voices;
    bit = 1;
    for (i = 0; i < 24; i++, v++) {
        if (v->lock != 2) {
            if (v->playing != 0 && v->trig == 0) {
                int envx = spu->v[i].envx;
                if (envx == 0 || v->timer < v->elapsed) {
                    v->playing = 0;
                    v->stop = 1;
                    if (v->active == 1) {
                        if (v->handle != 0) {
                            *v->handle = -1;
                        }
                        v->handle = 0;
                        v->active = 0;
                    }
                }
            }
            if (v->stop != 0) {
                if (v->keyon != 0) {
                    koff_mask |= bit;
                    v->keyon = 0;
                }
                v->stop = 0;
            }
            if (v->dirty != 0) {
                dirty_mask |= bit;
            }
            if (v->trig != 0) {
                kon_mask |= bit;
                if (v->keyon != 0) {
                    koff_mask |= bit;
                }
                v->keyon = 1;
                v->playing = 1;
                v->trig = 0;
            }
        }
        bit <<= 1;
        if (v->playing != 0) {
            v->age++;
            if (v->timer != 0) {
                v->elapsed += spu->v[i].pitch;
            }
        }
    }
    v = g_gtmenu_spu_voices;
    if (koff_mask != 0) {
        spu->koff_lo = koff_mask;
        spu->koff_hi = koff_mask >> 16;
    }
    if (dirty_mask != 0) {
        struct SpuVoiceReg *sv = spu->v;
        do {
            if (dirty_mask & 1) {
                unsigned char d = v->dirty;
                v->dirty = 0;
                if (d & 1) {
                    sv->pitch = v->pitch;
                }
                if (d & 2) {
                    int vl = v->vol.channels.l & 0x7fff;
                    int vr = v->vol.channels.r & 0x7fff;
                    sv->vol_l = vl;
                    sv->vol_r = vr;
                }
                if (d & 4) {
                    unsigned short a1 = v->adsr1;
                    unsigned short a2 = v->adsr2;
                    unsigned short ssa = v->ssa;
                    sv->adsr1 = a1;
                    sv->adsr2 = a2;
                    sv->ssa = ssa;
                }
            }
            dirty_mask >>= 1;
            sv++;
            v++;
        } while (dirty_mask != 0);
    }
    if (kon_mask != 0) {
        spu->kon_lo = kon_mask;
        spu->kon_hi = kon_mask >> 16;
    }
    if (g_gtmenu_spu_voice_state.dirty_rev != 0) {
        unsigned int rev_mask = 0;
        v = g_gtmenu_spu_voices;
        bit = 1;
        for (i = 0; i < 24; i++, v++, bit <<= 1) {
            if (v->rev != 0) {
                rev_mask |= bit;
            }
        }
        spu->eon_lo = rev_mask;
        spu->eon_hi = rev_mask >> 16;
        g_gtmenu_spu_reverb_dirty = 0;
    }
}
