extern unsigned char g_gtend_pad_packets[][64];

unsigned char *pad_get_raw_packet(unsigned int port_slot)
{
    unsigned char *p = g_gtend_pad_packets[port_slot >> 2];

    if ((p[1] & 0xf0) == 0x80) {
        p += ((port_slot & 3) << 3) + 2;
    }
    return p;
}
