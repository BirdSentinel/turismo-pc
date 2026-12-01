#include <sys/types.h>
#include <libspu.h>
#include "gtos_state.h"

int compute_state_checksum();
void spu_set_transfer_mode();
int spu_set_transfer_addr();
int crt_memset();

void gtmenu_spu_state_load(GtosSpuState *state)
{
    int checksum;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuRead((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    checksum = compute_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != checksum) {
        crt_memset(state, 0, sizeof(*state));
        state->magic = GTOS_STATE_MAGIC;
    }
}
