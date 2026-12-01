#ifdef VERSION_US
int shell_stub_zero_us(void)
{
    return 0;
}

asm("\t.globl\tget_car_name_stub\nget_car_name_stub = shell_stub_zero_us\n");
#endif
