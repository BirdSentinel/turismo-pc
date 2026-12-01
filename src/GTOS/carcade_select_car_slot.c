/* Car arcade: puts a car in a preview slot, restarting the slot's upload when the car changes. */
extern char g_gtos_car_preview_selected[];
extern int g_gtos_car_preview_stage;

void carcade_select_car_slot(int car, int slot)
{
    char *selected;

    selected = g_gtos_car_preview_selected + slot;
    if (*selected != car) {
        *selected = car;
        ((char *)&g_gtos_car_preview_stage)[slot] = 0;
    }
}
