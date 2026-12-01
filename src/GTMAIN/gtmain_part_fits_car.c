/* Tells whether a part-table row belongs to a car: each part category from 15 on holds the
   row's car id at its own offset. */
extern unsigned char k_gtmain_part_car_id_offsets[];
char *table_row();
int gtmain_part_fits_car(int car_id, int category, int part, int db)
{
    int row_car_id;

    row_car_id = *(short *)(table_row(category, part, db) + k_gtmain_part_car_id_offsets[category - 15]);
    return car_id == row_car_id;
}
asm("\t.globl\tpart_fits_car\npart_fits_car =gtmain_part_fits_car\n");
static unsigned char k_gtmain_part_car_id_offsets[24] = { 0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10, 0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00 };
