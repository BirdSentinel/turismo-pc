/* Power text: up to four digits without leading zeros, then the unit suffix.
   Western builds print hp, scaling the PS value by 1000/1014. */
int crt_strcpy();

void format_power(char *text, int value, char *suffix)
{
    int digit;
    int started;

#if defined(VERSION_US) || defined(VERSION_EU)
    value = value * 1000 / 1014;
#endif
    started = 0;
    digit = value / 1000;
    if (digit > 0) {
        *text++ = '0' + digit;
        value -= digit * 1000;
        started = 1;
    }
    digit = value / 100;
    if ((digit <= 0) & (started == 0))
        goto tens;
    *text++ = '0' + digit;
    value -= digit * 100;
    started = 1;

tens:
    digit = value / 10;
    if ((digit <= 0) & (started == 0))
        goto ones;
    *text++ = '0' + digit;
    value -= digit * 10;

ones:
    *text++ = '0' + value;
    crt_strcpy(text, suffix);
}
