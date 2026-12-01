#include "inst_bank.h"

extern char inst_bank_buf[];
extern int inst_bank;
int menu_img_load();
void spu_dma_upload();
void heap_free(void *ptr);
void *crt_memcpy(void *dst, const void *src, unsigned int n);

#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_west_sfx_desc_offset;
#endif

void gtmenu_load_inst_bank(char *name)
{
    struct InstBank *file;
    struct InstBank *bank;
    char *buf;
#if defined(VERSION_US) || defined(VERSION_EU)
    int sum, i;
    int count;
    struct Prog **progs;
#endif

    file = (struct InstBank *)menu_img_load(name);
    bank = inst_bank_relocate(file, 0x1010);
    spu_dma_upload(0x1010, bank->spu_data, bank->spu_data_size);
    buf = inst_bank_buf;
    crt_memcpy(buf, file, bank->header_size);
    inst_bank = (int)inst_bank_relocate((struct InstBank *)buf, 0x1010);
    heap_free(file);
#if defined(VERSION_US) || defined(VERSION_EU)
    sum = 0;
    count = 9;
    progs = ((struct InstBank *)inst_bank)->progs;
    for (i = 0; i < count; i++) {
        sum += progs[i]->count;
    }
    g_gtmenu_west_sfx_desc_offset = sum;
#endif
}
