#ifdef VERSION_EU
int part_count_stub_eu(void)
{
    return 0;
}

int get_part_count(void)
{
    return 0;
}

asm("\t.globl\tget_car_name_stub\nget_car_name_stub = get_part_count\n");
#endif
