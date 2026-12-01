void parts_mark_car_owned();
int is_special_race_car();

int parts_sync_special_car(int car_entry)
{
    int v1;

    if (is_special_race_car(car_entry) != 0) {
        parts_mark_car_owned(car_entry);
        v1 = 1;
    } else {
        v1 = 0;
    }
    return v1;
}
