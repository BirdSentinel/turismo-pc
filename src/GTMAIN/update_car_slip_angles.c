void car_calc_slip_angles(char *);

void update_car_slip_angles(char *a0, int a1)
{
    int i;
    for (i = 0; i < a1; i++) {
        car_calc_slip_angles(a0 + i * 3380 + 40);
    }
}
