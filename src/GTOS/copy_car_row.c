/* Copies a car's 0x182-byte database row into its parameter block. */
int crt_memcpy();

int copy_car_row(int car, int row)
{
    return crt_memcpy(car, row, 0x182);
}
