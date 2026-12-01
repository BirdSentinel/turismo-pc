#include "garage_save.h"

extern char g_gtmenu_save_payload[];
unsigned int compute_state_checksum(unsigned char *data, unsigned int size);
int crt_memcpy();

void save_pack_buffer(GarageSave *save)
{
    int i;

    crt_memcpy(save, g_gtmenu_save_payload, sizeof(*save));
    for (i = 0; i < save->count; i++) {
        save->cars[i].code++;
    }
    save->checksum = compute_state_checksum((unsigned char *)save, sizeof(*save) - sizeof(save->checksum));
}
