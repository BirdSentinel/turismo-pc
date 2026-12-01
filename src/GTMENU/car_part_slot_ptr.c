/* Owned-parts bitfield offsets (one bit per part, 21 part types from PART_ENGINE_BALANCE):
   unused byte table, per-type part counts, and cumulative byte offsets. */
static unsigned int k_gtmenu_part_owned_bit_tables[28] = {
    0x0a080604, 0x12100e0c, 0x1a181614, 0x22201e1c, 0x2a282624, 0x0000002c,
    0x00a500a5, 0x01ef00a5, 0x00a500a5, 0x01ef00a5, 0x014a01ef, 0x01ef01ef,
    0x00a501ef, 0x00a50084, 0x01ef01ef, 0x060401ef, 0x00000294,
    0x00150000, 0x003f002a, 0x0092007d, 0x00bc00a7, 0x013800fa, 0x01a00162,
    0x021c01de, 0x02420231, 0x02950257, 0x031102d3, 0x000003d2,
};
asm("\t.globl\tk_gtmenu_part_owned_off_biased\nk_gtmenu_part_owned_off_biased = k_gtmenu_part_owned_bit_tables + 0x26\n");
extern unsigned short k_gtmenu_part_owned_off_biased[];

int car_part_slot_ptr(int owned, int part)
{
    return owned + k_gtmenu_part_owned_off_biased[part];
}
