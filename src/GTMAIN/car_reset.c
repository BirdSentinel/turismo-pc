#include "car_physics.h"
extern int g_gtmain_ai_rubberband_mode;
extern int g_gtmain_ai_handicap_global_scale;

void car_reset(int car)
{
    int i;
    int v4;
    int v5;
    int settings;
    int j;
    int k;

#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned short scale = g_gtmain_ai_handicap_global_scale;
#else
    unsigned short scale = 0x1000;
#endif

    *(short *)(car + 0x6cc) = 0;
    *(short *)(car + 0x6ce) = 0;
    *(short *)(car + 0x6f0) = 0;
    *(short *)(car + 0x6f2) = 0;
    *(int *)(car + 0x6d0) = 0;
    *(int *)(car + 0x6d4) = 0;
    *(int *)(car + 0x6d8) = 0;
    *(int *)(car + 0x6dc) = 0;
    *(int *)(car + 0x6e0) = 0;
    *(int *)(car + 0x6e4) = 0;
    *(int *)(car + 0x6e8) = 0;
    *(int *)(car + 0x6ec) = 0;
    *(short *)(car + 0x6a6) = scale;
    switch (*(unsigned char *)&g_gtmain_ai_rubberband_mode) {
    case 1:
        *(short *)(car + 0x6a8) = 0x1000;
        break;
    case 0:
    case 2:
        *(short *)(car + 0x6a8) = 0;
        break;
    }
    i = 0;
    *(short *)(car + 0xe) = 0;
    *(short *)(car + 0x34) = 0;
    *(short *)(car + 0x36) = 0;
    *(int *)(car + 0x700) = 0;
    *(short *)(car + 0x1a) = 0;
    *(int *)(car + 0x710) = 0;
    *(short *)(car + 0x71c) = 0;
    *(short *)(car + 0x71e) = 0;
    do {
        *(char *)(car + i + 0x714) = 0;
    } while (++i < 8);
    settings = car + 0x194;
    v4 = *(int *)(car + 0x660);
    *(int *)(car + 0x6b0) = 0;
    *(int *)(car + 0x6b4) = 0;
    *(int *)(car + 0x6b8) = 0;
    *(short *)(car + 0x10) = 0;
    *(short *)(car + 0x12) = 0;
    *(short *)(car + 0x14) = 0;
    *(short *)(car + 0x16) = 0;
    *(short *)(car + 0x18) = 0;
    *(char *)(car + 0x7ae) = 0;
    *(char *)(car + 0x7af) = 0;
    *(char *)(car + 0x6ab) = 0;
    v5 = 0x800000LL / v4;
    if (*(int *)(car + 0x4bc) >= v5) {
        *(short *)(car + 0x76a) = 0x1000;
    } else {
        *(short *)(car + 0x76a) = ((long long)*(int *)(settings + 0x328) << 12) / v5;
    }

    *(short *)(car + 0x32) = -1;
    *(short *)(car + 0x7a2) = 0;
    *(short *)(car + 0x7a0) = 0;
    *(short *)(car + 0x7a6) = 0;
    *(short *)(car + 0x7a4) = 0;
    *(short *)(car + 0x30) = 0;
    *(int *)(car + 0x690) = 0;
    *(int *)(car + 0x694) = 0;
    *(char *)(car + 0x7aa) = 0;
    *(int *)(car + 0x1c) = 0;
    *(short *)(car + 0x24) = 0;
    *(char *)(car + 0x20) = 1;
    *(short *)(car + 0x26) = 0;
    *(char *)(car + 0x21) = 0;
    *(short *)(car + 0x22) = 0;
    *(short *)(car + 0x2a) = 0;
    *(short *)(car + 2) = 0;
    *(char *)(car + 0x69a) = 0;
    *(char *)(car + 0x6f6) = 0;
    *(char *)(car + 0x6f7) = 0;
    car_reset_wheels((CarPhys *)car);
    j = 0;
    *(int *)(car + 0x6bc) = 0;
    *(int *)(car + 0x6c0) = 0;
    *(char *)(car + 0x69b) = 0;
    *(int *)(car + 0x760) = 0;
    *(int *)(car + 0x6c4) = 0;
    *(int *)(car + 0x6c8) = 0;
    *(char *)(car + 0x6f8) = 0;
    *(char *)(car + 0x6f9) = 0;
    *(int *)(car + 0x704) = 0;
    *(int *)(car + 0x708) = 0;
    *(char *)(car + 0x69e) = 0;
    *(char *)(car + 0x6a2) = 0;
    *(char *)(car + 0x6a3) = 0;
    *(int *)(car + 0x770) = 0;
    *(int *)(car + 0x774) = 0;
    *(int *)(car + 0x784) = 0;
    *(int *)(car + 0x788) = 0;
    *(int *)(car + 0x78c) = 0;
    *(int *)(car + 0x790) = 0;
    *(int *)(car + 0x794) = 0;
    *(int *)(car + 0x798) = 0;
    *(int *)(car + 0x79c) = 0;
    do {
        *(short *)((j << 1) + car + 0x7b4) = 0;
    } while (++j < 2);
    k = 0;
    *(char *)(car + 0x6aa) = 0;
    *(char *)(car + 1) = 0;
    do {
        *(int *)((k << 2) + car + 0x7b8) = 0;
    } while (++k < 2);
}
