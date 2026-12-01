/* Owned parts: one bitmap per part category from 15 on, bit part - 1 set when that part is owned. */
static unsigned short k_gtmain_part_bitmap_offsets[22];

/* The bitmap of category in the owned-parts block at owned. */
int part_owned_bits(int owned, int category)
{
    return owned + k_gtmain_part_bitmap_offsets[category - 15];
}
asm("\t.globl\tpart_owned_bitmap\npart_owned_bitmap = part_owned_bits\n");
/* Parts in each category's bitmap; nothing reads this table. */
static unsigned short k_gtmain_part_bitmap_bits[22] = { 0x00a5, 0x00a5, 0x00a5, 0x01ef, 0x00a5, 0x00a5, 0x00a5, 0x01ef, 0x01ef, 0x014a, 0x01ef, 0x01ef, 0x01ef, 0x00a5, 0x0084, 0x00a5, 0x01ef, 0x01ef, 0x01ef, 0x0604, 0x0294, 0x0000 };
/* Byte offset of each category's bitmap in the owned-parts block. */
static unsigned short k_gtmain_part_bitmap_offsets[22] = { 0x0000, 0x0015, 0x002a, 0x003f, 0x007d, 0x0092, 0x00a7, 0x00bc, 0x00fa, 0x0138, 0x0162, 0x01a0, 0x01de, 0x021c, 0x0231, 0x0242, 0x0257, 0x0295, 0x02d3, 0x0311, 0x03d2, 0x0000 };
