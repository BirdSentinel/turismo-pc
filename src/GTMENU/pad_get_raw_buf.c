extern unsigned char g_gtmenu_pad_latched_buf[0xb0];

unsigned char *pad_get_raw_buf(unsigned int port)
{
    unsigned char *p = g_gtmenu_pad_latched_buf + ((port >> 2) << 6);

    if ((p[1] & 0xf0) == 0x80) {
        p += ((port & 3) << 3) + 2;
    }
    return p;
}
