#include "sound_driver.h"
#include "inst_bank.h"

int sound_archive_path();
int archive_read_header();
int archive_load_entry();
int crt_memcpy();
void gtmain_load_inst_bank(struct InstBank *bank, unsigned int spu_addr, int buf, int buf_size, int index)
{
    int path;
    int header;
    struct InstBank *loaded;
    int header_buf[512];
    int lba;

    path = sound_archive_path();
    header = archive_read_header(path, (int)&lba, (int)&header_buf, 0x800);
    loaded = (struct InstBank *)archive_load_entry(path, header, lba, index, buf, 0);
    crt_memcpy(bank, loaded, loaded->spu_data);
    inst_bank_relocate(loaded, spu_addr);
    inst_bank_relocate(bank, spu_addr);
    spu_upload_samples(bank->spu_base, (unsigned char *)loaded->spu_data, loaded->spu_data_size);
}
