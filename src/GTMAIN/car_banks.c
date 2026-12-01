#include "game_mode.h"
#include "inst_bank.h"

/* Race sound: loads the instrument banks of the player's car, and of the second
   player's in a 2P battle, when the cars change. */

/* Two instrument bank ids at +0x176 of each 386-byte car record. */
typedef struct {
    unsigned short bank0;
    unsigned char between_banks_padding[8];
    unsigned short bank1;
    unsigned char padc[386 - 12];
} CarBankIds;

extern int g_gtmain_car_engine_inst_ptrs;
extern char g_gtmain_car_engine_inst_buf[];
extern short g_gtmain_car_engine_loaded_ids[];
extern char g_gtmain_car_specs[];
extern unsigned char g_gtmain_active_event_kind;

int load_engine_audio_bank();
int archive_read_header();
int sound_archive_path();

void load_car_banks(void)
{
    int ids[4];
    char buf[4096];
    int header;
    int count;
    int changed;
    int i;
    CarBankIds *cars = (CarBankIds *)(g_gtmain_car_specs + 0x176);

    ids[0] = cars[0].bank0;
    ids[1] = cars[0].bank1;
    if (g_gtmain_active_event_kind == GAME_MODE_2P_BATTLE) {
        count = 4;
        ids[2] = cars[1].bank0;
        ids[3] = cars[1].bank1;
    } else {
        count = 3;
        ids[2] = 54;
        ids[3] = -1;
    }

    changed = 0;
    for (i = 0; i < 4; i++) {
        if (i < count && g_gtmain_car_engine_loaded_ids[i] != ids[i]) {
            changed = 1;
        }
        g_gtmain_car_engine_loaded_ids[i] = ids[i];
    }

    if (changed) {
        int stream;
        int spu_addr;
        int offset;

        stream = archive_read_header(sound_archive_path(), &header, buf, 4096);
        spu_addr = 0x2c800;
        offset = 0;
        for (i = 0; i < count; i++) {
            struct InstBank *res;

            (&g_gtmain_car_engine_inst_ptrs)[i] = (int)(g_gtmain_car_engine_inst_buf + offset);
            res = (struct InstBank *)load_engine_audio_bank(g_gtmain_car_engine_inst_buf + offset, spu_addr, stream, header, ids[i] + 3);
            offset += (res->header_size + 3) & ~3;
            spu_addr += (res->spu_data_size + 15) & ~15;
        }
    }
}
