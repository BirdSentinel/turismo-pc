char *str_skip_token(char *s, char sep)
{
    char c;

    while ((c = *s) != 0) {
        s++;
        if (c == sep || (sep == 0 && (c == '\t' || c == ' ' || c == ','))) {
            break;
        }
    }
    return s;
}
