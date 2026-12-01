int crt_atoi(const char *s)
{
    int sign;
    int val;
    int c;

    while ((c = *s) != 0 && (c == '\t' || c == ' ')) {
        s++;
    }
    sign = c;
    if (sign == '+' || sign == '-') {
        s++;
    }
    val = 0;
    while ((unsigned int)((c = *s++) - '0') < 10) {
        val *= 10;
        val += c - '0';
    }
    if (sign == '-') {
        val = -val;
    }
    return val;
}
