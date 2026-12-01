/* Sets the destination and word-rounded length of the next read; returns its
   length in 2048-byte sectors. */
extern unsigned int g_boot_cd_read_rem;
extern char *g_boot_cd_read_dst;

int cd_set_read_buf(char *buf, int len)
{
    int size;

    size = len + 3 & -4;
    g_boot_cd_read_rem = size;
    g_boot_cd_read_dst = buf;
    return (unsigned int)(size + 0x7ff) >> 0xb;
}
