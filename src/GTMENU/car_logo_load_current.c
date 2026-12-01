int garage_get_car();
int garage_get_current_car();
int car_db_get_table();
int car_logo_load();

int car_logo_load_current(void)
{
    int v1;
    int v2;
    int v3;
    int v4;

    v1 = car_db_get_table(0xd) + 0x18;
    if (garage_get_current_car() >= 0) {
        v3 = garage_get_current_car();
        v4 = *(unsigned short *)garage_get_car(v3) & 0xfff;
        v2 = car_logo_load(v1 + ((v4 << 3) - v4 << 6));
    } else {
        v2 = 0;
    }
    return v2;
}
