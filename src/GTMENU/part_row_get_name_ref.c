/* Finds a part row's text keys: each part table keeps them at its own offset in the row. */
static unsigned char k_gtmenu_part_text_offsets[24] = {
    0x18, 0x0c, 0x14, 0x10, 0x00, 0x18, 0x18, 0x0c, 0x3c, 0x18, 0x08, 0x1c,
    0x18, 0x18, 0x0c, 0x14, 0x0c, 0x0c, 0x40, 0x0c, 0x30, 0x00, 0x00, 0x00,
};
extern int k_gtmenu_part_text_off_biased;
char *table_row();

int part_row_get_name_ref(int table, int id, int db)
{
    /* kept: indexing k_gtmenu_part_text_offsets[table - 15] relocates against the section and moves the data */
    return table_row(table, id, db) + *(unsigned char *)((int)&k_gtmenu_part_text_off_biased + table);
}
