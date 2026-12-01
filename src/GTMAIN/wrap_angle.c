int wrap_angle(int a)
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
