/* Copies a whole car spec record; build_tuned_car_spec uses it for a part that replaces the spec. */
int crt_memcpy();

int copy_car_spec(int dst, int src)
{
    return crt_memcpy(dst, src, 0x182);
}
