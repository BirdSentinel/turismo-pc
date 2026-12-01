int crt_memset();

void reset_car_buffer(char *buf, int keep)
{
    int value;

    if (buf != 0) {
        if (keep == 0) {
            crt_memset(buf, 0, 0x2018);
            value = -1;
        } else {
            crt_memset(buf + 0x12, 0, 5);
            value = *(int *)buf;
            *(short *)(buf + 0xc) = 0;
            *(short *)(buf + 0xe) = 0;
            *(int *)(buf + 4) = value;
            value = -1;
        }
        *(int *)(buf + 8) = value;
    }
}
