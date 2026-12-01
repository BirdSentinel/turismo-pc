/* Time text: whether a time string is in the hours form ("H-MM'SS"t"). */
int time_has_hours(char *text)
{
    return (unsigned char)text[0] - '0' < 10U & text[1] == '-';
}
