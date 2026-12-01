/* Default records: names the two top entries of a record table "G.T.GOLD" and "G.T.SILVER". */
#include "records.h"

static const char s_silver[] = "G.T.SILVER";
static const char s_gold[] = "G.T.GOLD";
static char *k_boot_default_rank_names[2] = { (char *)s_gold, (char *)s_silver };
void crt_strcpy();

void init_gold_silver_entries(RecordEntry *entries, int *times)
{
    int i;

    for (i = 0; i < 2; i++) {
        crt_strcpy(entries[i].name, k_boot_default_rank_names[i]);
        entries[i].time = times[i];
    }
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_prim_buf_1, 32768\n"
);
