/* Memory card directory read: copies the head of each of the card's 15 directory frames. */
#include "mc_dir_frame.h"

int mc_read_sector(long, unsigned char *);
void crt_memcpy(char *, char *, int);

static int mc_read_directory(McDirFrame *dir)
{
    unsigned char frame[128];
    int i;
    for (i = 0; i < 15; i++) {
        if (mc_read_sector(i + 1, frame) == 0) {
            return 0;
        }
        crt_memcpy((char *)&dir[i], (char *)frame, sizeof(McDirFrame));
    }
    return 1;
}
asm("\t.globl\tmc_read_dir_frames\nmc_read_dir_frames = mc_read_directory\n");
