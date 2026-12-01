extern unsigned char g_gtmain_pad_snapshot_buf[];

unsigned char *pad_raw_buffer(unsigned int a0)
{
    unsigned char *p = g_gtmain_pad_snapshot_buf + ((a0 >> 2) << 6);
    if ((p[1] & 0xf0) == 0x80) {
        p += ((a0 & 3) << 3) + 2;
    }
    return p;
}
