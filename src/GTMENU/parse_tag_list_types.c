char *parse_tag_ul(unsigned char *p)
{
    unsigned char value;

    p++;
    value = *p;
    switch (value) {
    case 0:
        break;
    case 1:
        value = 2;
        break;
    }
    return (char *)(p + 1);
}

char *parse_tag_ol(unsigned char *p)
{
    unsigned char value;

    p++;
    value = *p;
    switch (value) {
    case 0:
        break;
    case 1:
        value = 2;
        break;
    }
    return (char *)(p + 1);
}
