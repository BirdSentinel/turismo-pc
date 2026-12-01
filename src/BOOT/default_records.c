#include "records.h"

struct Board {
    char hdr[0x18];
    RecordEntry rows[3][8][8];
};

int k_boot_default_record_times[3][8][2] = {
    {
        { 0x000087be, 0x00008980 },
        { 0x00006720, 0x0000684c },
        { 0x00006df6, 0x00006f54 },
        { 0x000060e0, 0x0000639c },
        { 0x00005c62, 0x00005eec },
        { 0x000066ee, 0x00006978 },
        { 0x00006496, 0x000066bc },
        { 0x0001368c, 0x00013a74 },
    },
    {
        { 0x00007e90, 0x000080e8 },
        { 0x000060b8, 0x00006270 },
        { 0x0000a730, 0x0000a8c0 },
        { 0x00009218, 0x0000959c },
        { 0x000075f8, 0x000077ec },
        { 0x00006626, 0x00006784 },
        { 0x0000733c, 0x00007918 },
        { 0x00010040, 0x000101d0 },
    },
    {
        { 0x0000f9f6, 0x0000feb0 },
        { 0x0001514e, 0x000153d8 },
        { 0x0001cc78, 0x0001d45c },
#if defined(VERSION_US) || defined(VERSION_EU)
        { 0x00013326, 0x00013a74 },
#else
        { 0x00013326, 0x000135c4 },
#endif
        { 0x00013970, 0x00013ccc },
        { 0x000159dc, 0x00015d9c },
#if defined(VERSION_US) || defined(VERSION_EU)
        { 0x0001ed7a, 0x0001fbd0 },
#else
        { 0x0001ed7a, 0x0001f2d4 },
#endif
        { 0x0001c2e4, 0x0001c778 },
    },
};

void init_default_records(struct Board *board)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            init_gold_silver_entries(board->rows[i][j], k_boot_default_record_times[i][j]);
        }
    }
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_gtos_state, 46048\n"
#if defined(VERSION_US) || defined(VERSION_EU)
    "\t.comm\tg_boot_gtzip_unpack_buf_data, 327680\n"
#else
    "\t.comm\tg_boot_gtzip_unpack_buf_data, 163840\n"
#endif
);
