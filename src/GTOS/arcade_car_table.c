#include "sequence.h"

#include <sys/types.h>
#include <stdio.h>
#include "texture_sprite.h"

extern const char g_mfr_car_afb7n[];
extern const char g_mfr_car_afc7n[];
extern const char g_mfr_car_altsn[];
extern const char g_mfr_car_amian[];
extern const char g_mfr_car_arodn[];
extern const char g_mfr_car_cc67n[];
extern const char g_mfr_car_ccamn[];
extern const char g_mfr_car_ccrcn[];
extern const char g_mfr_car_ccrvn[];
extern const char g_mfr_car_dcphn[];
extern const char g_mfr_car_dvpgn[];
extern const char g_mfr_car_dvprn[];
extern const char g_mfr_car_hcvon[];
extern const char g_mfr_car_hinrn[];
extern const char g_mfr_car_hnssn[];
extern const char g_mfr_car_hprvn[];
extern const char g_mfr_car_ld7cn[];
extern const char g_mfr_car_ld7vn[];
extern const char g_mfr_car_mecln[];
extern const char g_mfr_car_mfton[];
extern const char g_mfr_car_mgntn[];
extern const char g_mfr_car_mlnnn[];
extern const char g_mfr_car_mmgrn[];
extern const char g_mfr_car_n18nn[];
extern const char g_mfr_car_npron[];
extern const char g_mfr_car_nr34n[];
extern const char g_mfr_car_ns23n[];
extern const char g_mfr_car_nzxsn[];
extern const char g_mfr_car_sipbn[];
extern const char g_mfr_car_sipdn[];
extern const char g_mfr_car_slgan[];
extern const char g_mfr_car_slgbn[];
extern const char g_mfr_car_tcegn[];
extern const char g_mfr_car_tmr2n[];
extern const char g_mfr_car_tsoan[];
extern const char g_mfr_car_tspnn[];
extern const char g_mfr_car_ttron[];
extern const char g_mfr_car_vcrbn[];
extern const char g_mfr_car_vgr5n[];
extern const char g_mfr_car_vgrfn[];

static signed char g_gtos_car_spinner_frame = 0;

#if defined(VERSION_US) || defined(VERSION_EU)
const char *k_gtos_arcade_maker_car_codes[10][4] = {
    { g_mfr_car_nr34n, g_mfr_car_nzxsn, g_mfr_car_n18nn, g_mfr_car_npron },
    { g_mfr_car_hnssn, g_mfr_car_hprvn, g_mfr_car_hinrn, g_mfr_car_hcvon },
    { g_mfr_car_afb7n, g_mfr_car_afc7n, g_mfr_car_amian, g_mfr_car_arodn },
    { g_mfr_car_mgntn, g_mfr_car_mecln, g_mfr_car_mfton, g_mfr_car_mmgrn },
    { g_mfr_car_ld7cn, g_mfr_car_ld7vn, g_mfr_car_ld7cn, g_mfr_car_ld7cn },
    { g_mfr_car_ccamn, g_mfr_car_ccrcn, g_mfr_car_ccrvn, g_mfr_car_cc67n },
    { g_mfr_car_tspnn, g_mfr_car_tcegn, g_mfr_car_tmr2n, g_mfr_car_tsoan },
    { g_mfr_car_sipbn, g_mfr_car_slgbn, g_mfr_car_sipdn, g_mfr_car_slgan },
    { g_mfr_car_dcphn, g_mfr_car_dvpgn, g_mfr_car_dvprn, g_mfr_car_dvprn },
    { g_mfr_car_vcrbn, g_mfr_car_vgr5n, g_mfr_car_vgrfn, g_mfr_car_vgrfn },
};
TextureSprite g_gtos_car_spinner_sprite = { 0x1f, 0, 0x7cfd90d8, 32, 32, (32 << 16) | 32 };
unsigned int k_gtos_car_spinner_uvcluts[] = {
    0x7cfd90d8, 0x7cfe90d8, 0x7cff90d8, 0x7d3c90d8,
    0x7d3d90d8, 0x7d3e90d8, 0x7d3f90d8, 0x7d7c90d8,
    0x7d7d90d8, 0x7d7e90d8, 0x7d7f90d8, 0x7dbc90d8,
    0x7dbd90d8
};
#else
const char *k_gtos_arcade_maker_car_codes[10][4] = {
    { g_mfr_car_sipbn, g_mfr_car_slgbn, g_mfr_car_sipdn, g_mfr_car_slgan },
    { g_mfr_car_tspnn, g_mfr_car_tcegn, g_mfr_car_tmr2n, g_mfr_car_ttron },
    { g_mfr_car_nr34n, g_mfr_car_ns23n, g_mfr_car_n18nn, g_mfr_car_npron },
    { g_mfr_car_hnssn, g_mfr_car_hprvn, g_mfr_car_hinrn, g_mfr_car_hcvon },
    { g_mfr_car_afb7n, g_mfr_car_afc7n, g_mfr_car_amian, g_mfr_car_altsn },
    { g_mfr_car_mgntn, g_mfr_car_mlnnn, g_mfr_car_mfton, g_mfr_car_mmgrn },
    { g_mfr_car_ld7cn, g_mfr_car_ld7vn, g_mfr_car_ld7cn, g_mfr_car_ld7cn },
    { g_mfr_car_ccamn, g_mfr_car_ccrcn, g_mfr_car_ccrvn, g_mfr_car_ccrvn },
    { g_mfr_car_dcphn, g_mfr_car_dvpgn, g_mfr_car_dvprn, g_mfr_car_dvprn },
    { g_mfr_car_vcrbn, g_mfr_car_vgr5n, g_mfr_car_vgrfn, g_mfr_car_vgrfn },
};
TextureSprite g_gtos_car_spinner_sprite = { 0x1f, 0, 0x7dfcc0d8, 32, 32, (32 << 16) | 32 };
unsigned int k_gtos_car_spinner_uvcluts[] = {
    0x7dfcc0d8, 0x7dfdc0d8, 0x7dfec0d8, 0x7dffc0d8,
    0x7e3cc0d8, 0x7e3dc0d8, 0x7e3ec0d8, 0x7e3fc0d8,
    0x7e7cc0d8, 0x7e7dc0d8, 0x7e7ec0d8, 0x7e7fc0d8,
    0x7ebcc0d8
};
#endif

#ifdef VERSION_EU
int car_code_index();
#else
int car_code_index();
#endif

int arcade_car_index(int maker_index, int car_slot)
{
#ifdef VERSION_EU
    return car_code_index(k_gtos_arcade_maker_car_codes[maker_index][car_slot]);
#else
    return car_code_index(k_gtos_arcade_maker_car_codes[maker_index][car_slot]);
#endif
}

#if defined(VERSION_US) || defined(VERSION_EU)
const char g_mfr_car_vgrfn[8] = "vgrfn";
const char g_mfr_car_vgr5n[8] = "vgr5n";
const char g_mfr_car_vcrbn[8] = "vcrbn";
const char g_mfr_car_dvprn[8] = "dvprn";
const char g_mfr_car_dvpgn[8] = "dvpgn";
const char g_mfr_car_dcphn[8] = "dcphn";
const char g_mfr_car_slgan[8] = "slgan";
const char g_mfr_car_sipdn[8] = "sipdn";
const char g_mfr_car_slgbn[8] = "slgbn";
const char g_mfr_car_sipbn[8] = "sipbn";
const char g_mfr_car_tsoan[8] = "tsoan";
const char g_mfr_car_tmr2n[8] = "tmr2n";
const char g_mfr_car_tcegn[8] = "tcegn";
const char g_mfr_car_tspnn[8] = "tspnn";
const char g_mfr_car_cc67n[8] = "cc67n";
const char g_mfr_car_ccrvn[8] = "ccrvn";
const char g_mfr_car_ccrcn[8] = "ccrcn";
const char g_mfr_car_ccamn[8] = "ccamn";
const char g_mfr_car_ld7vn[8] = "ld7vn";
const char g_mfr_car_ld7cn[8] = "ld7cn";
const char g_mfr_car_mmgrn[8] = "mmgrn";
const char g_mfr_car_mfton[8] = "mfton";
const char g_mfr_car_mecln[8] = "mecln";
const char g_mfr_car_mgntn[8] = "mgntn";
const char g_mfr_car_arodn[8] = "arodn";
const char g_mfr_car_amian[8] = "amian";
const char g_mfr_car_afc7n[8] = "afc7n";
const char g_mfr_car_afb7n[8] = "afb7n";
const char g_mfr_car_hcvon[8] = "hcvon";
const char g_mfr_car_hinrn[8] = "hinrn";
const char g_mfr_car_hprvn[8] = "hprvn";
const char g_mfr_car_hnssn[8] = "hnssn";
const char g_mfr_car_npron[8] = "npron";
const char g_mfr_car_n18nn[8] = "n18nn";
const char g_mfr_car_nzxsn[8] = "nzxsn";
const char g_mfr_car_nr34n[8] = "nr34n";
#else
const char g_mfr_car_vgrfn[8] = "vgrfn";
const char g_mfr_car_vgr5n[8] = "vgr5n";
const char g_mfr_car_vcrbn[8] = "vcrbn";
const char g_mfr_car_dvprn[8] = "dvprn";
const char g_mfr_car_dvpgn[8] = "dvpgn";
const char g_mfr_car_dcphn[8] = "dcphn";
const char g_mfr_car_ccrvn[8] = "ccrvn";
const char g_mfr_car_ccrcn[8] = "ccrcn";
const char g_mfr_car_ccamn[8] = "ccamn";
const char g_mfr_car_ld7vn[8] = "ld7vn";
const char g_mfr_car_ld7cn[8] = "ld7cn";
const char g_mfr_car_mmgrn[8] = "mmgrn";
const char g_mfr_car_mfton[8] = "mfton";
const char g_mfr_car_mlnnn[8] = "mlnnn";
const char g_mfr_car_mgntn[8] = "mgntn";
const char g_mfr_car_altsn[8] = "altsn";
const char g_mfr_car_amian[8] = "amian";
const char g_mfr_car_afc7n[8] = "afc7n";
const char g_mfr_car_afb7n[8] = "afb7n";
const char g_mfr_car_hcvon[8] = "hcvon";
const char g_mfr_car_hinrn[8] = "hinrn";
const char g_mfr_car_hprvn[8] = "hprvn";
const char g_mfr_car_hnssn[8] = "hnssn";
const char g_mfr_car_npron[8] = "npron";
const char g_mfr_car_n18nn[8] = "n18nn";
const char g_mfr_car_ns23n[8] = "ns23n";
const char g_mfr_car_nr34n[8] = "nr34n";
const char g_mfr_car_ttron[8] = "ttron";
const char g_mfr_car_tmr2n[8] = "tmr2n";
const char g_mfr_car_tcegn[8] = "tcegn";
const char g_mfr_car_tspnn[8] = "tspnn";
const char g_mfr_car_slgan[8] = "slgan";
const char g_mfr_car_sipdn[8] = "sipdn";
const char g_mfr_car_slgbn[8] = "slgbn";
const char g_mfr_car_sipbn[8] = "sipbn";
#endif

extern signed char g_gtos_arcade_car_color_cnt[][4];
extern signed char g_gtos_arcade_seq_playing;
extern struct SeqBank *g_gtos_arcade_seq_bank;
extern int g_gtos_arcade_seq_inst_bank;
extern struct GtosSequence g_gtos_arcade_bgm_sequence;

int arcade_car_color_count(int a0, int a1)
{
    return g_gtos_arcade_car_color_cnt[a0][a1];
}

void arcade_midi_stop(void)
{
    const char *v1;
    signed char *v2;
    int v3;

    v1 = "stop midi.\n";
    printf(v1);
    v2 = &g_gtos_arcade_seq_playing;
    v3 = *v2;
    if (v3 != 0) {
        seq_stop(&g_gtos_arcade_bgm_sequence);
    }
    *v2 = 0;
    printf(v1);
}

void arcade_midi_start(int a0)
{
    signed char *st = &g_gtos_arcade_seq_playing;
    struct GtosSequence *buf;
    printf("start midi %d.\n", a0);
    if (*st != 0) {
        seq_stop(&g_gtos_arcade_bgm_sequence);
    }
    buf = &g_gtos_arcade_bgm_sequence;
    seq_init(buf, &g_gtos_arcade_seq_bank->entries[a0], (struct InstBank *)g_gtos_arcade_seq_inst_bank);
    seq_start(buf);
    *st = 1;
    printf("start midi %d.\n", a0);
}

void arcade_cursor_anim_tick(void)
{
    signed char *frame = &g_gtos_car_spinner_frame;

    ++*frame;
    if (*frame >= 13)
        *frame = 0;
    g_gtos_car_spinner_sprite.uvclut = k_gtos_car_spinner_uvcluts[*frame];
}
