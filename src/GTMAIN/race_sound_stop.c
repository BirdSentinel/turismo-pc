void stop_car_sounds();
void xa_stop(int);

void stop_race_sound(void)
{
    stop_car_sounds();
    xa_stop(1);
}
