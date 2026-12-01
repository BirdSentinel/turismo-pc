/* Loads instrument bank index of the sound archive through buf, keeps its header at dst
   and uploads its samples to SPU RAM at spu_addr. */
#include "inst_bank.h"

void *arc_load_index(char *path, int *out_lba, void *buf, unsigned int size);
int env_get_sound_file();
struct ArchiveHeader;
void *arc_load_entry(char *, struct ArchiveHeader *, int, int, void *, unsigned int);
void spu_dma_upload();
int crt_memcpy();

void gtos_inst_bank_load(struct InstBank *dst, unsigned int spu_addr, void *buf, int size, int index)
{
    char *file;
    struct ArchiveHeader *header;
    struct InstBank *bank;
    int index_buf[512];
    int lba;

    file = (char *)env_get_sound_file();
    header = arc_load_index(file, &lba, index_buf, 0x800);
    bank = arc_load_entry(file, header, lba, index, buf, 0);
    crt_memcpy(dst, bank, bank->spu_data);
    inst_bank_relocate(bank, spu_addr);
    inst_bank_relocate(dst, spu_addr);
    spu_dma_upload(dst->spu_base, bank->spu_data, bank->spu_data_size);
}
