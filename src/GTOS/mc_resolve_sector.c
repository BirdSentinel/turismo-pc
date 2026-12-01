/* Memory card sector of a file's sector: follows the file's block links through a directory copy. */
#include "mc_dir_frame.h"

int mc_find_dir_entry();

int mc_resolve_sector(McDirFrame *dir, char *name, int sector)
{
    int block;
    int card_sector;

    block = mc_find_dir_entry(dir, name);
    if (block != -1) {
        for (;;) {
            if ((unsigned char)((unsigned int)sector < 0x40) == 0) {
                block = dir[block].next;
                sector -= 0x40;
                if (block != -1) {
                    continue;
                }
            }
            break;
        }
        if (block != -1) {
            card_sector = (block << 6) + sector + 0x40;
        } else {
            card_sector = -1;
        }
    } else {
        card_sector = -1;
    }
    return card_sector;
}
