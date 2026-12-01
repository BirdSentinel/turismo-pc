int angle_wrap_signed(int a)
{
    if (a < -2048) {
        do {
            a += 4096;
        } while (a < -2048);
    } else {
        while (a >= 2048) {
            a -= 4096;
        }
    }
    return a;
}

int angle_wrap_signed(int);

int shell_stub_zero_us(int a, int b)
{
    int d = angle_wrap_signed(a) - angle_wrap_signed(b);

    if (d >= 2048) {
        d -= 4096;
    } else if (d < -2048) {
        d += 4096;
    }
    return d;
}
