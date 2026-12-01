extern unsigned char g_boot_pad_poll_buf[0x80];

unsigned char *pad_get_packet(unsigned int port_slot)
{
    unsigned char *p = g_boot_pad_poll_buf + ((port_slot >> 2) << 6);

    if ((p[1] & 0xf0) == 0x80) {
        p += ((port_slot & 3) << 3) + 2;
    }
    return p;
}
