/* Steps a CD file load one frame: find the file, start the read, wait for it. */
#include <sys/types.h>
#include <libcd.h>

#include "cd_load.h"

/* g_boot_cd_load_req.state under its own symbol.
   kept: the plain form compiles differently; cause not established */
extern short g_boot_cd_load_state_state;
static unsigned short g_boot_cd_audio_vol = 0x7fff;
unsigned char g_boot_cd_intr_status = 0;
unsigned char g_boot_cd_pending_cmd = 0;
static unsigned char g_boot_cd_xa_done = 0;
unsigned char g_boot_cd_err_code = 4;
unsigned char g_boot_cd_io_state = 0;
unsigned char g_boot_cd_init_phase = 1;
int g_boot_cd_disc_type = 0;
int g_boot_cd_setmode_param = 0;
int cd_file_query_gtend();
int cd_set_sector_handler();
void cd_read_start();
int cd_is_idle();

int cd_load_poll(void)
{
    CdlFILE file;
    struct CdLoadReq *req;
    int state = g_boot_cd_load_state_state;
    int status = 1;

    req = &g_boot_cd_load_req;
    switch (state) {
    case CD_LOAD_SEARCH:
        if (cd_file_query_gtend(req->filename, &file) != 0) {
            status = 2;
        } else {
            int lba = CdPosToInt(&file.pos);
            unsigned int off = req->sector_off;
            unsigned int size = file.size;
            unsigned int max_sz;
            size -= off << 11;
            max_sz = req->max_size;
            lba += off;
            if (max_sz != 0 && max_sz < size) {
                size = max_sz;
                status = 4;
            }
            cd_set_sector_handler(0);
            cd_read_start(req->dst, lba, size);
            state = CD_LOAD_READ;
        }
        break;
    case CD_LOAD_READ:
        if (cd_is_idle() != 0) {
            state = CD_LOAD_DONE;
            status = 0;
            if (g_boot_cd_err_code != 0) {
                state = CD_LOAD_SEARCH;
                status = 3;
            }
        }
        break;
    default:
        status = 0;
        break;
    }

    req->state = state;
    req->status = status;
    return status;
}

asm(
    "\t.comm\tg_boot_pad_dma_buf, 128\n"
);
