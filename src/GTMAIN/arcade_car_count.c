int crt_getenv();
int crt_atoi();

static int arcade_car_count(void)
{
    int v1;

    v1 = crt_getenv((int)"arcade.car");
    return crt_atoi(v1);
}
