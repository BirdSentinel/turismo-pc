extern unsigned char k_gtmain_part_stage_offsets[];
char *table_row();

int part_stage(int part_category)
{
    int v1;

    v1 = *(char *)(table_row(part_category) + k_gtmain_part_stage_offsets[part_category - 15]);
    return v1;
}
asm("\t.globl\tpart_get_type\npart_get_type = part_stage\n");
static unsigned char k_gtmain_part_stage_offsets[24] = { 0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12, 0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00 };
