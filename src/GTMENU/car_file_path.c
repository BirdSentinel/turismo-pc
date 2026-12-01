/* The disc path of the car archive, looked up under the resource key "car.file". */
int crt_getenv();

int car_file_path(void)
{
    return crt_getenv((int)"car.file");
}
