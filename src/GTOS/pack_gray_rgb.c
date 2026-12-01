int pack_gray_rgb(int gray)
{
    int v1;

    v1 = gray & 0xff;
    return v1 | v1 << 8 | v1 << 0x10;
}
