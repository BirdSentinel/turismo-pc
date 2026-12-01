extern int g_gtmain_tex_slot_array_ptr;

int tex_slot_clut_ptr(int slot_index)
{
    return ((slot_index << 1) + slot_index << 3) + g_gtmain_tex_slot_array_ptr + 0x10;
}
