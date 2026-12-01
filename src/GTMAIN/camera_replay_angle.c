void camera_place_car_angle(char *, int, int);

void camera_update_replay_angle(char *a0)
{
    camera_place_car_angle(a0, a0[0x100], 164);
}
