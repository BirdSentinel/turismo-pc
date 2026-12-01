#ifndef CAR_SETUP_H
#define CAR_SETUP_H

#include <sys/types.h>

/* Car-parameter database rows of the adjustable parts, and the car record whose
   setup they fill.  Each part row carries the part's default settings, the
   min/max range and level count the setting sliders work over, and the id of
   the car it fits (what gtmain_part_fits_car compares). */

typedef struct SetupRange {
    u_char min;
    u_char max;
} SetupRange;

typedef struct Damper {
    u_char f1_bump;
    u_char f1_rev;
    u_char f2_bump;
    u_char f2_rev;
} Damper;

typedef struct SuspensionPart {
    u_char lead_padding[10];
    u_char camber_f;
    u_char ride_height_f;
    u_char spring_f;
    Damper damper_f;
    u_char camber_r;
    u_char ride_height_r;
    u_char spring_r;
    Damper damper_r;
    SetupRange camber_f_range;
    SetupRange ride_height_f_range;
    SetupRange spring_f_range;
    SetupRange damper_f_range[4];
    u_char damper_f_levels;
    SetupRange camber_r_range;
    SetupRange ride_height_r_range;
    SetupRange spring_r_range;
    SetupRange damper_r_range[4];
    u_char damper_r_levels;
    short car_id;
#if defined(VERSION_US) || defined(VERSION_EU)
    u_char tail_padding[0x10];
#else
    u_char tail_padding[0x14];
#endif
} SuspensionPart;

typedef struct StabilizerPart {
    u_char stabilizer;
    u_char levels;
    SetupRange range;
    short car_id;
#if defined(VERSION_US) || defined(VERSION_EU)
    u_char tail_padding[14];
#else
    u_char tail_padding[18];
#endif
} StabilizerPart;

typedef struct BrakePart {
    u_char brake_f;
    u_char brake_r;
    SetupRange brake_f_range;
    u_char brake_f_levels;
    SetupRange brake_r_range;
    u_char brake_r_levels;
    u_char before_car_id_padding[2];
    short car_id;
    u_char tail_padding[16];
} BrakePart;

typedef struct TurboPart {
    u_char lead_padding[0x10];
    u_char wastegate;
    u_char before_wastegate_range_padding[6];
    SetupRange wastegate_range;
    u_char before_car_id_padding;
    short car_id;
#if defined(VERSION_US) || defined(VERSION_EU)
    u_char tail_padding[0x1c];
#else
    u_char tail_padding[0x20];
#endif
} TurboPart;

typedef struct GearRange {
    short min;
    short max;
} GearRange;

/* gear_ratio and gear_range: 1st to 7th, then the final drive. */
typedef struct GearPart {
    u_char gear_count;
    u_char after_gear_count_padding;
    u_short gear_ratio[8];
    GearRange gear_range[8];
    short car_id;
#if defined(VERSION_US) || defined(VERSION_EU)
    u_char tail_padding[0x10];
#else
    u_char tail_padding[0x14];
#endif
} GearPart;

typedef struct AeroPart {
    u_char before_downforce_padding[8];
    u_char downforce_f;
    u_char downforce_r;
    SetupRange downforce_f_range;
    SetupRange downforce_r_range;
    short car_id;
    u_char tail_padding[0x10];
} AeroPart;

/* car_id: the car's id in its low 12 bits.  parts: the fitted part number of
   each category 15..35 (0 for none), reached through
   k_gtmain_car_part_slot_offsets.  Only the leading 0x5a bytes are declared. */
typedef struct TuneCar {
    u_short car_id;
    u_short after_car_id_reserved;
    u_short parts[21];
    u_short gear_ratio[8];
    u_char gear_count;
    u_char wastegate;
    u_char brake_f;
    u_char downforce_f;
    u_char stabilizer_f;
    u_char camber_f;
    u_char ride_height_f;
    u_char spring_f;
    Damper damper_f;
    u_char brake_f_level;
    u_char stabilizer_f_level;
    u_char damper_f_level;
    u_char brake_r;
    u_char downforce_r;
    u_char stabilizer_r;
    u_char camber_r;
    u_char ride_height_r;
    u_char spring_r;
    Damper damper_r;
    u_char brake_r_level;
    u_char stabilizer_r_level;
    u_char damper_r_level;
} TuneCar;

#endif
