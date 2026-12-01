/* Price lookup for a selected tuning part. */
#include "part_type.h"

int part_get_price(int item)
{
    const unsigned char *part = (const unsigned char *)item;
    int price = 0;

    switch (part[9]) {
    case PART_BRAKE_CONTROLLER: case PART_RACING_MODIFICATION:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 0x10);
        break;
    case PART_SUSPENSION:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 0x3c);
        break;
    case PART_TRANSMISSION:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 0x38);
        break;
    case PART_CLUTCH:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 0xc);
        break;
    case PART_MUFFLER:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 0x18);
        break;
    case PART_TURBINE:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 0x2c);
        break;
    case PART_WEIGHT_REDUCTION:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 4);
        break;
    case PART_ENGINE_BALANCE: case PART_ROM_TUNING: case PART_DISPLACEMENT_INCREASE:
    case PART_INTERCOOLER: case PART_NA_TUNING: case PART_PORT_POLISH:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 0x14);
        break;
    case PART_BRAKES: case PART_FLYWHEEL: case PART_DRIVE_SHAFT:
    case PART_FRONT_STABILIZER: case PART_REAR_STABILIZER: case PART_TIRES:
        price = *(const int *)(*(const unsigned char *const *)(part + 0xc) + 8);
        break;
    }
    return price;
}
