/* Marks every part installed on a car bought at the trade screen as owned. */
#include "part_type.h"

extern char g_gtmenu_owned_parts_bitfield[];
int car_part_slot_ptr();

/* A garage car record holds one unsigned short per PartType from
   PART_ENGINE_BALANCE, starting at byte 4: the installed part's id + 1, or 0. */
#define CAR_PART(car, type) ((unsigned short *)(car))[2 + (type) - PART_ENGINE_BALANCE]

#define MARK_OWNED(car, owned, type)                                        \
    if (CAR_PART(car, type) != 0) {                                         \
        unsigned char *bits = (unsigned char *)car_part_slot_ptr(owned, type); \
        int id = CAR_PART(car, type) - 1;                                   \
        bits[id >> 3] |= 1 << (id & 7);                                     \
    }

void parts_mark_traded_owned(void *car)
{
    char *owned = g_gtmenu_owned_parts_bitfield;

    MARK_OWNED(car, owned, PART_RACING_MODIFICATION)
    MARK_OWNED(car, owned, PART_ENGINE_BALANCE)
    MARK_OWNED(car, owned, PART_BRAKES)
    MARK_OWNED(car, owned, PART_CLUTCH)
    MARK_OWNED(car, owned, PART_ROM_TUNING)
    MARK_OWNED(car, owned, PART_DISPLACEMENT_INCREASE)
    MARK_OWNED(car, owned, PART_FLYWHEEL)
    MARK_OWNED(car, owned, PART_TRANSMISSION)
    MARK_OWNED(car, owned, PART_INTERCOOLER)
    MARK_OWNED(car, owned, PART_WEIGHT_REDUCTION)
    MARK_OWNED(car, owned, PART_MUFFLER)
    MARK_OWNED(car, owned, PART_NA_TUNING)
    MARK_OWNED(car, owned, PART_PORT_POLISH)
    MARK_OWNED(car, owned, PART_DRIVE_SHAFT)
    MARK_OWNED(car, owned, PART_TURBINE)
    MARK_OWNED(car, owned, PART_FRONT_STABILIZER)
    MARK_OWNED(car, owned, PART_REAR_STABILIZER)
    MARK_OWNED(car, owned, PART_SUSPENSION)
    MARK_OWNED(car, owned, PART_TIRES)
}
