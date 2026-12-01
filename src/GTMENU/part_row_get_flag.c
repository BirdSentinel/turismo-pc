static unsigned char k_gtmenu_part_stage_offsets[24] = {
    0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12,
    0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00,
};
asm("\t.globl\tk_gtmenu_part_text_off_biased\nk_gtmenu_part_text_off_biased = k_gtmenu_part_stage_offsets + 9\n");
extern int k_gtmenu_part_stage_off_biased;
char *table_row();

static int part_row_get_flag(int table_id)
{
    int v1;

    v1 = *(char *)(table_row(table_id) + *(unsigned char *)((int)&k_gtmenu_part_stage_off_biased + table_id));
    return v1;
}
