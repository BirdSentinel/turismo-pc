void camera_update_driver(char *);
void camera_update_countdown(char *);
void camera_orbit_car(char *);

void camera_update_car(char *a0)
{
    switch (a0[0xfd]) {
    case 0:
        camera_update_driver(a0);
        break;
    case 1:
        camera_update_countdown(a0);
        break;
    case 2:
        camera_orbit_car(a0);
        break;
    }
}
