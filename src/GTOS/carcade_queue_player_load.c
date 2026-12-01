extern char g_gtos_carcade_bank_status[];
extern char g_gtos_menu_cmd_maker_p1[];
void carcade_prepare_maker_slots();

void carcade_queue_player_load(int bank)
{
    int v1;

    v1 = *(char *)((int)&g_gtos_menu_cmd_maker_p1 + bank);
    *(char *)((int)&g_gtos_carcade_bank_status + bank) = 1;
    carcade_prepare_maker_slots(v1, bank);
}
