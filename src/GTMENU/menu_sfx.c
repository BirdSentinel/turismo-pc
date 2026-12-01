/* Menu sound effects: each id plays an instrument-bank sample at its own volume and pan. */
#include "spu_voice.h"
#include "inst_bank.h"


extern struct VoiceDesc g_gtmenu_sfx_voice_desc;

static void sfx_trigger_voice(struct Sample *desc, int ch, int note, int vol, int pan)
{
    struct VoiceDesc *cmd = &g_gtmenu_sfx_voice_desc;
    spu_pan_volume(&cmd->vol, vol, pan);
    if (note >= 0) {
        g_gtmenu_sfx_voice_desc.pitch = spu_note_to_pitch(note << 8, desc->base_note);
    } else {
        cmd->pitch = spu_note_to_pitch(desc->min_note << 8, desc->base_note);
    }
    cmd->length = desc->adsr1;
    cmd->adsr = desc->adsr2_and_len;
    cmd->ssa = desc->spu_off;
    cmd->prio = desc->prio;
    cmd->rev = desc->rev;
    gtmenu_voice_play((signed char *)ch, cmd);
}

struct SeEntry {
    unsigned char id;
    signed char note;
    unsigned char vol;
    unsigned char pan;
};

#if defined(VERSION_US) || defined(VERSION_EU)
struct SeEntry g_gtmenu_sfx_entry_table[12] = {
    { 0, -1, 40, 64 }, { 1, -1, 70, 64 }, { 2, -1, 70, 64 }, { 3, -1, 60, 64 },
    { 4, -1, 80, 64 }, { 5, -1, 50, 64 }, { 6, -1, 50, 64 }, { 7, -1, 80, 64 },
    { 8, -1, 60, 0 }, { 9, -1, 60, 127 }, { 10, -1, 60, 0 }, { 11, -1, 60, 127 },
};
#else
struct SeEntry g_gtmenu_sfx_entry_table[13] = {
    { 0, -1, 40, 64 }, { 1, -1, 70, 64 }, { 2, -1, 70, 64 }, { 3, -1, 60, 64 },
    { 4, -1, 80, 64 }, { 5, -1, 50, 64 }, { 6, -1, 50, 64 }, { 7, -1, 80, 64 },
    { 8, -1, 60, 0 }, { 9, -1, 60, 127 }, { 10, -1, 60, 0 }, { 11, -1, 60, 127 },
    { 12, -1, 85, 64 },
};
#endif
int g_gtmenu_exit_flags = 0;
extern int se_volume;
extern int inst_bank;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_west_sfx_desc_offset;
#endif

void menu_play_sfx_gtmenu(int id)
{
    int vol;
    struct SeEntry *e;
    int bank;

    vol = *(unsigned short *)&se_volume;
    e = g_gtmenu_sfx_entry_table + id;
    vol = vol * e->vol >> 7;
    bank = inst_bank;
    if (id == 8 || id == 10) {
        struct SeEntry *pair = g_gtmenu_sfx_entry_table + (id + 1);
        int pair_vol = *(unsigned short *)&se_volume * pair->vol >> 7;
#if defined(VERSION_US) || defined(VERSION_EU)
        sfx_trigger_voice(((struct InstBank *)bank)->samples + (pair->id + g_gtmenu_west_sfx_desc_offset), 0, pair->note, pair_vol, pair->pan);
#else
        sfx_trigger_voice(((struct InstBank *)bank)->samples + pair->id, 0, pair->note, pair_vol, pair->pan);
#endif
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    sfx_trigger_voice(((struct InstBank *)bank)->samples + (e->id + g_gtmenu_west_sfx_desc_offset), 0, e->note, vol, e->pan);
#else
    sfx_trigger_voice(((struct InstBank *)bank)->samples + e->id, 0, e->note, vol, e->pan);
#endif
}
