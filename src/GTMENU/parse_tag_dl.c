int parse_tag_dl(int cursor)
{
    int v1;

    v1 = *(char *)cursor;
    cursor = cursor + 1;
    if ((v1 & 0x80) == 0) {
        ++cursor;
    }
    return cursor;
}
