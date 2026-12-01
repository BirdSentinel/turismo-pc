/* Car parts: the type byte of a part's record. */
static unsigned char k_gtos_part_type_byte_offsets[24];
char *table_row();

int part_get_type(int category, int part, char *data)
{
    return *(table_row(category, part, data) + k_gtos_part_type_byte_offsets[category - 15]);
}

static unsigned char k_gtos_part_type_byte_offsets[24] = {
    0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12,
    0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00,
};
