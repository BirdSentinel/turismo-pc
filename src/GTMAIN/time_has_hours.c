/* Time text: tell the hours form ("1-23'45\"6") from the minutes form. */
int time_has_hours(unsigned char *str)
{
    unsigned char c0;
    int c1;

    c0 = str[0];
    c1 = (char)str[1];
    return (c0 - '0' < 10u) & (c1 == '-');
}
