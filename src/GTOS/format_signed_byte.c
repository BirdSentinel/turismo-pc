/* Writes a small signed number as decimal text, without leading zeros. */
void format_signed_byte(int value, int out)
{
    char *buf = (char *)out;
    int hundreds;
    int small;

    hundreds = 0;
    if (value < 0) {
        value = -value;
        *buf++ = '-';
    }
    if (value >= 100) {
        hundreds = 1;
        *buf++ = value / 100 + '0';
        value %= 100;
    }
    small = value < 10;
    /* kept: the plain form compiles differently; cause not established */
    if ((small ^ 1) | hundreds) {
        *buf++ = value / 10 + '0';
        value %= 10;
    }
    buf[0] = value + '0';
    buf[1] = 0;
}
