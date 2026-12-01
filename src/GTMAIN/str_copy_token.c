char *str_copy_token(char *s, char *dst, char sep)
{
    char c;

    while ((c = *s) != 0) {
        s++;
        if (c == sep || (sep == 0 && (c == '\t' || c == ' ' || c == ','))) {
            break;
        }
        *dst++ = c;
    }
    *dst = 0;
    return s;
}
