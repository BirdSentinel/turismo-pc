#include "carcade.h"

struct Slot {
    int f0;
    int f4;
    int f8;
    int f12;
    signed char f16;
    char pad[3];
};
extern signed char g_gtos_carcade_load_slot;
extern signed char g_gtos_carcade_load_part;
extern signed char k_gtos_carcade_maker_base_entries[];
extern signed char g_gtos_carcade_stream_busy;
extern struct Slot g_gtos_carcade_slots[][4];

int carcade_read_maker_step(int a0, int a1)
{
    signed char *st = &g_gtos_carcade_read_state;
    int r = 0;

    switch (*st) {
    case CARCADE_IDLE:
        *st = CARCADE_START;
    case CARCADE_START:
    case CARCADE_READING:
        switch (g_gtos_carcade_load_part) {
        case 0:
            carcade_read_entry(g_gtos_carcade_load_slot * 2 + k_gtos_carcade_maker_base_entries[a0], g_gtos_carcade_slots[a1][g_gtos_carcade_load_slot].f0);
            break;
        case 1:
        {
            int idx = g_gtos_carcade_load_slot;
            int p = idx * 2;
            int t = k_gtos_carcade_maker_base_entries[a0] + 1;
            carcade_read_entry(p + t, g_gtos_carcade_slots[a1][idx].f8);
            break;
        }
        }
        break;
    case CARCADE_DONE:
    {
        signed char *sub = &g_gtos_carcade_load_part;
        *st = CARCADE_IDLE;
        switch (*sub) {
        case 0:
            *sub = 1;
            break;
        case 1:
        {
            signed char *idx = &g_gtos_carcade_load_slot;
            g_gtos_carcade_slots[a1][*idx].f16 = 1;
            *sub = 0;
            (*idx)++;
            break;
        }
        }
        if (g_gtos_carcade_load_slot >= 4) {
            r = 1;
            g_gtos_carcade_stream_busy = 0;
        }
        break;
    }
    }
    return r;
}
