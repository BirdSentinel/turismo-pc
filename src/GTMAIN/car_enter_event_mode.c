int car_set_drive_mode();

static int car_enter_race_state(int car)
{
    return car_set_drive_mode(car, 0);
}
