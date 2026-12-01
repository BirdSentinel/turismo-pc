int gtmenu_strcasecmp(char *s1, char *s2)
{
    char c1, c2;

    do {
        c1 = *s1++;
        c2 = *s2++;
        if (c1 >= 'a' && c1 <= 'z')
            c1 -= 32;
        if (c2 >= 'a' && c2 <= 'z')
            c2 -= 32;
        if (c1 != c2)
            return c1 - c2;
    } while (c1 != 0);
    return 0;
}
