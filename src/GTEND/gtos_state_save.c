#include <sys/types.h>
#include <libspu.h>
extern int g_gtend_session_vsync_ticks;
int spu_set_transfer_addr();
void spu_set_transfer_mode();
int gtos_state_checksum();

#include "gtos_state.h"

typedef struct {
    short volumeLeft;
    short volumeRight;
    short other[6];
} SpuVoiceRegisters;
int spu_set_transfer_addr(int);
void spu_set_transfer_mode(int);
int gtos_state_checksum(const void *, unsigned long);

void gtos_state_save(GtosSpuState *state)
{
    int elapsed;
    int i;

#ifdef VERSION_EU
    elapsed = g_gtend_session_vsync_ticks / 50;
#else
    elapsed = g_gtend_session_vsync_ticks / 60;
#endif
    state->magic = GTOS_STATE_MAGIC;
    *(int *)&state->data[0x3c] += elapsed;
    state->checksum = gtos_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    for (i = 0; i < 24; ++i) {
        volatile SpuVoiceRegisters *voices = (volatile SpuVoiceRegisters *)0x1f801c00;
        voices[i].volumeRight = 0;
        voices[i].volumeLeft = 0;
    }
    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuWrite((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}
