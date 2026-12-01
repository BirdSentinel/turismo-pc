static int mc_setting_slot_valid(int slot_index)
{
    return (unsigned char)(slot_index < 0x78);
}
asm("\t.globl\tsetting_slot_valid\nsetting_slot_valid = mc_setting_slot_valid\n");
