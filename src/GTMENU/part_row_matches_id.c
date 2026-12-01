/* Tests whether a part row's car id field holds the given car id. */
static unsigned char k_gtmenu_part_carid_offsets[24] = {
    0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10,
    0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00,
};
asm("\t.globl\tk_gtmenu_part_stage_off_biased\nk_gtmenu_part_stage_off_biased = k_gtmenu_part_carid_offsets + 9\n");
extern unsigned char k_gtmenu_part_carid_off_biased[];
char *table_row();

static int part_row_matches_id(int car_id, int table, int id, void *db)
{
    int row_car_id;

    row_car_id = *(short *)(table_row(table, id, db) + k_gtmenu_part_carid_off_biased[table]);
    return car_id == row_car_id;
}
