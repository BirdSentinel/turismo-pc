int path_is_separator(int ch)
{
    int v1;
    int v2;

    v1 = ch << 0x18 >> 0x18;
    if (v1 == 0x2f || v1 == 0x5c) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}
