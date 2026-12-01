#include "menu_list.h"

void carcade_select_car_slot();
void carcade_queue_player_load();
void carcade_cancel_all_loads();

int machine_select_return(void)
{
    int v1;

    carcade_cancel_all_loads();
    carcade_queue_player_load(0);
    v1 = g_gtos_machine_select_list.selected;
    carcade_select_car_slot(v1, 0);
    return 0;
}
