#include "mc_request.h"

int mc_wait_idle_gtmenu();
int mc_write_blocks();
int mc_create_save_file();

int mc_request_write(MemoryCardRequest *mc, const char *name, void *buf, int blocks)
{
    short status;
    int sectors;

    status = mc_wait_idle_gtmenu();
    mc->status = status;
    sectors = blocks << 6;
    if (status != 1) {
        return 2;
    }
    if (mc_write_blocks(name, buf, 0, sectors) == 0) {
        if (mc_create_save_file(name, blocks) == 0) {
            return 3;
        }
        if (mc_write_blocks(name, buf, 0, sectors) == 0) {
            return 2;
        }
    }
    mc->state = MC_REQUEST_WAIT_WRITE;
    return 0;
}
