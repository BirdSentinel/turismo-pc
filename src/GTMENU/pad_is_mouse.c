/* Whether the pad on a port reports type 1 (the PlayStation mouse) in the high nibble of its second byte. */
extern int g_gtmenu_pad_latched_type_byte;

int pad_is_mouse(int port)
{
    return (unsigned char)((*(unsigned char *)((int)&g_gtmenu_pad_latched_type_byte + ((unsigned int)port >> 2) * 64) & 0xf0 ^ 0x10) == 0);
}
