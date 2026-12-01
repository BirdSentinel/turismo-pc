/* Part database: the text references in a part row, at its table's offset (tables 15 on). */
extern unsigned char k_gtmain_part_text_offsets[];
char *table_row();

int part_info_ptr(int table, int id, int db)
{
    return table_row(table, id, db) + k_gtmain_part_text_offsets[table - 15];
}
unsigned char k_gtmain_part_text_offsets[24] = { 0x18, 0x0c, 0x14, 0x10, 0x00, 0x18, 0x18, 0x0c, 0x3c, 0x18, 0x08, 0x1c, 0x18, 0x18, 0x0c, 0x14, 0x0c, 0x0c, 0x40, 0x0c, 0x30, 0x00, 0x00, 0x00 };
unsigned char k_gtmain_car_part_slot_offsets[24] = { 0x04, 0x06, 0x08, 0x0a, 0x0c, 0x0e, 0x10, 0x12, 0x14, 0x16, 0x18, 0x1a, 0x1c, 0x1e, 0x20, 0x22, 0x24, 0x26, 0x28, 0x2a, 0x2c, 0x00, 0x00, 0x00 };

asm("\t.globl k_gtmain_car_part_field_offsets\nk_gtmain_car_part_field_offsets = k_gtmain_part_text_offsets + 9\n");
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl k_gtmain_part_category_offset_alias\nk_gtmain_part_category_offset_alias = k_gtmain_part_text_offsets + 9\n");
#endif
