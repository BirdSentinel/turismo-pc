#include "sound_driver.h"

extern char g_gtmain_race_prim_pool_0[];
int archive_load_entry();
int sound_archive_path();
int crt_memcpy();
int engine_bank_relocate();

/* Loads engine sound bank `index` of the sound archive into the race primitive pool,
   copies its head to bank, relocates both to spu_addr and uploads its samples there. */
int load_engine_audio_bank(int bank, int spu_addr, int header, int base_sector, int index)
{
    int path;
    int loaded;

    path = sound_archive_path();
    loaded = archive_load_entry(path, header, base_sector, index, (int)g_gtmain_race_prim_pool_0, 0);
    crt_memcpy(bank, loaded, *(int *)(loaded + 8));
    engine_bank_relocate(loaded, spu_addr);
    engine_bank_relocate(bank, spu_addr);
    spu_upload_samples(*(int *)(bank + 0xc), *(unsigned char **)(loaded + 0x14), *(unsigned long *)(loaded + 0x10));
    return bank;
}
