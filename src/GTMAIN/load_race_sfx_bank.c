extern char g_gtmain_common_inst_bank_hdr[];
extern char g_gtmain_race_prim_pool_0[];
void gtmain_load_inst_bank();

void load_race_sfx_bank(int bank_index)
{
    gtmain_load_inst_bank((int)g_gtmain_common_inst_bank_hdr, 0x1010, (int)g_gtmain_race_prim_pool_0, 0x500, bank_index);
}
