int crt_getenv(int);

int get_car_file(void)
{
    return crt_getenv((int)"car.file");
}
