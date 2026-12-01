int car_set_drive_mode();

static int car_enter_finish_mode(int car)
{
    return car_set_drive_mode(car, 1);
}
