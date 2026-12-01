#ifndef CAR_SPEC_H
#define CAR_SPEC_H

/* One arcade car, 4 per maker. flags: bits 0-3 badge, bits 4-5 drivetrain icon, bits 6-7 class (A + n). */
typedef struct {
    unsigned char maker_logo;
    unsigned char flags;
    unsigned char stats[3];
    unsigned char pad_05;
    short image;
    short power;
} CarSpec;

extern char g_gtos_arcade_car_spec_table[];

#endif
