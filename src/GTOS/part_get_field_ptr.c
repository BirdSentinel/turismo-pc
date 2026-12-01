/* Car parts: a field of a part's record at a per-category offset; nothing calls it. */
extern unsigned char k_gtos_part_field_offset_table[];
char *table_row();

static char *part_get_field_ptr(int category, int part, char *data)
{
    return table_row(category, part, data) + k_gtos_part_field_offset_table[category - 15];
}
