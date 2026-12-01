extern int g_gtmain_tex_slot_array_ptr;

int tex_slot_tpage_ptr(int slot_idx)
{
    return ((slot_idx << 1) + slot_idx << 3) + g_gtmain_tex_slot_array_ptr + 0x12;
}
