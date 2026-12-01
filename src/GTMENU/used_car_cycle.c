int game_day_get();

int used_car_cycle_index(void)
{
    int v1;
    int v2;
    int v3;
    int v4;

    v1 = game_day_get();
    v2 = v1 / 0x258;
    v4 = v1 % 0x258;
    return v1 % 0x258 / 0xa;
}
