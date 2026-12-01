/* Whether a part's database row names the given car. */
#include "part_table.h"

extern unsigned char part_car_offset[24];

int part_fits_car(int car, int category, int part, int data)
{
    int id;

    id = *(short *)(table_row(category, part, (struct DbHdr *)data) + part_car_offset[category - 15]);
    return (unsigned char)((car ^ id) == 0);
}

/* Byte offset of the car id in each category's part row, from category 15. */
static unsigned char part_car_offset[24] = {
    0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10,
    0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00,
};
