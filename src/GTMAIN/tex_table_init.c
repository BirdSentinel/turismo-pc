extern int g_gtmain_tex_slot_array_ptr;
extern int g_gtmain_tex_slot_count;

void tex_table_init(int slot_table)
{
    g_gtmain_tex_slot_array_ptr = slot_table;
    g_gtmain_tex_slot_count = 0;
}
