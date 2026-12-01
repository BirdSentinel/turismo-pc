/* Fills the car list with the parts of one parts-database table that fit the
   current garage car. */
#include "car_list.h"
#include "part_type.h"

extern char g_gtmenu_car_list_primary[];
void item_list_append();
struct CarListItem *item_list_alloc_node(void);
void *garage_get_car(int);
int garage_get_current_car(void);

typedef struct {
    unsigned char before_count_padding[0xe];
    unsigned short count;
    unsigned char after_count_padding[0x8];
} PartTableHdr;

/* Record size of each parts-database table. */
#if defined(VERSION_US) || defined(VERSION_EU)
#define PART_SIZE_SUSPENSION 72
#define PART_SIZE_TRANSMISSION 68
#define PART_SIZE_CLUTCH 24
#define PART_SIZE_MUFFLER 36
#define PART_SIZE_ROM_TUNING 32
#define PART_SIZE_INTERCOOLER 32
#define PART_SIZE_TURBINE 56
#define PART_SIZE_FLYWHEEL 20
#else
#define PART_SIZE_SUSPENSION 76
#define PART_SIZE_TRANSMISSION 72
#define PART_SIZE_CLUTCH 28
#define PART_SIZE_MUFFLER 40
#define PART_SIZE_ROM_TUNING 36
#define PART_SIZE_INTERCOOLER 36
#define PART_SIZE_TURBINE 60
#define PART_SIZE_FLYWHEEL 24
#endif
#define PART_SIZE_RACING_MODIFICATION 32
#define PART_SIZE_BRAKES 24
#define PART_SIZE_PORT_POLISH 32
#define PART_SIZE_ENGINE_BALANCE 32
#define PART_SIZE_NA_TUNING 36
#define PART_SIZE_WEIGHT_REDUCTION 20
#define PART_SIZE_DISPLACEMENT_INCREASE 32

static __inline__ int part_fits_car(int part_type, unsigned char *base, int i, short car_id)
{
    char match = 0;

    switch (part_type) {
    case PART_RACING_MODIFICATION:
        if (*(unsigned short *)(base + i * PART_SIZE_RACING_MODIFICATION + 14) == car_id) {
            match = 1;
        }
        break;
    case PART_BRAKES:
        if (*(unsigned short *)(base + i * PART_SIZE_BRAKES + 4) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_BRAKES + 3) != 0xff) {
            match = 1;
        }
        break;
    case PART_SUSPENSION:
        if (*(unsigned short *)(base + i * PART_SIZE_SUSPENSION + 54) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_SUSPENSION + 56) != 0xff) {
            match = 1;
        }
        break;
    case PART_TRANSMISSION:
        if (*(unsigned short *)(base + i * PART_SIZE_TRANSMISSION + 50) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_TRANSMISSION + 1) != 0xff) {
            match = 1;
        }
        break;
    case PART_CLUTCH:
        if (*(unsigned short *)(base + i * PART_SIZE_CLUTCH + 6) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_CLUTCH + 8) != 0xff) {
            match = 1;
        }
        break;
    case PART_MUFFLER:
        if (*(unsigned short *)(base + i * PART_SIZE_MUFFLER + 16) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_MUFFLER + 18) != 0xff) {
            match = 1;
        }
        break;
    case PART_ROM_TUNING:
        if (*(unsigned short *)(base + i * PART_SIZE_ROM_TUNING + 16) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_ROM_TUNING + 18) != 0xff) {
            match = 1;
        }
        break;
    case PART_PORT_POLISH:
        if (*(unsigned short *)(base + i * PART_SIZE_PORT_POLISH + 16) == car_id) {
            match = 1;
        }
        break;
    case PART_INTERCOOLER:
        if (*(unsigned short *)(base + i * PART_SIZE_INTERCOOLER + 16) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_INTERCOOLER + 18) != 0xff) {
            match = 1;
        }
        break;
    case PART_ENGINE_BALANCE:
        if (*(unsigned short *)(base + i * PART_SIZE_ENGINE_BALANCE + 16) == car_id) {
            match = 1;
        }
        break;
    case PART_NA_TUNING:
        if (*(unsigned short *)(base + i * PART_SIZE_NA_TUNING + 16) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_NA_TUNING + 19) != 0xff) {
            match = 1;
        }
        break;
    case PART_TURBINE:
        if (*(unsigned short *)(base + i * PART_SIZE_TURBINE + 26) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_TURBINE + 43) != 0xff) {
            match = 1;
        }
        break;
    case PART_WEIGHT_REDUCTION:
        if (*(unsigned short *)(base + i * PART_SIZE_WEIGHT_REDUCTION + 2) == car_id) {
            match = 1;
        }
        break;
    case PART_DISPLACEMENT_INCREASE:
        if (*(unsigned short *)(base + i * PART_SIZE_DISPLACEMENT_INCREASE + 16) == car_id) {
            match = 1;
        }
        break;
    case PART_FLYWHEEL:
    case PART_DRIVE_SHAFT:
    case PART_FRONT_STABILIZER:
    case PART_REAR_STABILIZER:
    case PART_TIRES:
        if (*(unsigned short *)(base + i * PART_SIZE_FLYWHEEL + 4) == car_id &&
            *(unsigned char *)(base + i * PART_SIZE_FLYWHEEL + 6) != 0xff) {
            match = 1;
        }
        break;
    case PART_BRAKE_CONTROLLER:
    case 0x13:
        break;
    }
    return match;
}

void part_list_populate(signed char unused0, signed char unused1, int part_type)
{
    PartTableHdr *hdr;
    unsigned char *base;
    short car_id;
    int i;

    hdr = (PartTableHdr *)car_db_get_table(part_type);
    base = (unsigned char *)hdr + 0x18;
    if (garage_get_current_car() < 0) {
        return;
    }

    car_id = (*(unsigned short *)garage_get_car(garage_get_current_car()) & 0xfff) + 1;
    for (i = 0; i < hdr->count; i++) {
        if (part_fits_car(part_type, base, i, car_id) != 0) {
            struct CarListItem *item = item_list_alloc_node();
            item->kind = 1;
            item->list_type = part_type;
            switch (part_type) {
            case PART_RACING_MODIFICATION:
                item->entry.part = base + i * PART_SIZE_RACING_MODIFICATION;
                break;
            case PART_BRAKES:
                item->entry.part = base + i * PART_SIZE_BRAKES;
                break;
            case PART_SUSPENSION:
                item->entry.part = base + i * PART_SIZE_SUSPENSION;
                break;
            case PART_TRANSMISSION:
                item->entry.part = base + i * PART_SIZE_TRANSMISSION;
                break;
            case PART_CLUTCH:
                item->entry.part = base + i * PART_SIZE_CLUTCH;
                break;
            case PART_MUFFLER:
                item->entry.part = base + i * PART_SIZE_MUFFLER;
                break;
            case PART_ROM_TUNING:
                item->entry.part = base + i * PART_SIZE_ROM_TUNING;
                break;
            case PART_PORT_POLISH:
                item->entry.part = base + i * PART_SIZE_PORT_POLISH;
                break;
            case PART_INTERCOOLER:
                item->entry.part = base + i * PART_SIZE_INTERCOOLER;
                break;
            case PART_ENGINE_BALANCE:
                item->entry.part = base + i * PART_SIZE_ENGINE_BALANCE;
                break;
            case PART_NA_TUNING:
                item->entry.part = base + i * PART_SIZE_NA_TUNING;
                break;
            case PART_TURBINE:
                item->entry.part = base + i * PART_SIZE_TURBINE;
                break;
            case PART_WEIGHT_REDUCTION:
                item->entry.part = base + i * PART_SIZE_WEIGHT_REDUCTION;
                break;
            case PART_DISPLACEMENT_INCREASE:
                item->entry.part = base + i * PART_SIZE_DISPLACEMENT_INCREASE;
                break;
            case PART_FLYWHEEL:
            case PART_DRIVE_SHAFT:
            case PART_FRONT_STABILIZER:
            case PART_REAR_STABILIZER:
            case PART_TIRES:
                item->entry.part = base + i * PART_SIZE_FLYWHEEL;
                break;
            case PART_BRAKE_CONTROLLER:
            case 0x13:
                break;
            }
            item->index = i;
            item_list_append(g_gtmenu_car_list_primary, item);
        }
    }
}
