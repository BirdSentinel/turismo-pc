#include <sys/types.h>
#include <stdio.h>
#include <libcd.h>

#include "carcade.h"

extern unsigned char g_gtos_cd_drive_ready_state;
extern CdlFILE g_gtos_carcade_cd_file;
extern int g_gtos_carcade_base_lba;
extern char g_gtos_carcade_hdr_buf[];
void *arc_load_index(char *path, int *out_lba, void *buf, unsigned int size);
int cd_find_file();
void cd_read_start();
int cd_is_idle();

void carcade_read_index(void)
{
    CarcadeIndex *index;
    int count;

    index = arc_load_index("carcade.dat", &g_gtos_carcade_base_lba, g_gtos_carcade_hdr_buf, 0x1000);
    count = index->count;
    g_gtos_carcade_index = index;
    printf("arcs = %d\n", count);
}

void carcade_read_entry(int entry, int buf)
{
    signed char *state;
    int lba;

    state = &g_gtos_carcade_read_state;
    switch (*state) {
    case CARCADE_START:
        if (cd_find_file("carcade.dat", &g_gtos_carcade_cd_file) == -1) {
            return;
        }
        lba = CdPosToInt(&g_gtos_carcade_cd_file.pos);
        cd_read_start(buf, lba + (g_gtos_carcade_index->entries[entry].offset >> 11),
                      g_gtos_carcade_index->entries[entry].size + 3 & ~3);
        *state = CARCADE_READING;
        return;
    case CARCADE_READING:
        if (cd_is_idle() != 0) {
            *state = CARCADE_DONE;
            if (g_gtos_cd_drive_ready_state != 0) {
                *state = CARCADE_START;
            }
        }
    }
}
