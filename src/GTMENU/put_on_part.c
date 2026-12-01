#include "part_type.h"
extern int g_gtmenu_tune_selected_part_ptr;
void set_part_settings();

void put_on_part(unsigned short *car)
{
    int part;
    unsigned short id;
    unsigned char type;
    int fitted;

    part = g_gtmenu_tune_selected_part_ptr;
    id = *(unsigned short *)(part + 0xa);
    type = *(unsigned char *)(part + 9);
    fitted = id + 1;
    switch (type) {
    case PART_BRAKES:
        car[3] = fitted;
        break;
    case PART_BRAKE_CONTROLLER:
        car[4] = fitted;
        break;
    case PART_CLUTCH:
        car[5] = fitted;
        break;
    case 0x13:
        car[6] = fitted;
        break;
    case PART_ROM_TUNING:
        car[7] = fitted;
        break;
    case PART_FLYWHEEL:
        car[9] = fitted;
        break;
    case PART_TRANSMISSION:
        car[10] = fitted;
        break;
    case PART_INTERCOOLER:
        car[11] = fitted;
        break;
    case PART_MUFFLER:
        car[13] = fitted;
        break;
    case PART_DRIVE_SHAFT:
        car[16] = fitted;
        break;
    case PART_FRONT_STABILIZER:
        car[18] = fitted;
        break;
    case PART_REAR_STABILIZER:
        car[19] = fitted;
        break;
    case PART_SUSPENSION:
        car[20] = fitted;
        break;
    case PART_TIRES:
        car[21] = fitted;
        break;
    case PART_NA_TUNING:
        car[14] = fitted;
        if (car[22] != 0) {
            car[22] = 0;
        }
        break;
    case PART_TURBINE:
        car[22] = fitted;
        if (car[14] != 0) {
            car[14] = 0;
        }
        break;
    }
    set_part_settings(car, type, *(int *)(g_gtmenu_tune_selected_part_ptr + 0xc));
}
