/* CD: sets where a read goes and its length in whole words; returns the 2048-byte sectors it spans. */
extern unsigned int g_gtmenu_cd_read_bytes_rem;
extern char *g_gtmenu_cd_read_dst_ptr;

int cd_set_read_buffer(char *dst, int size)
{
    unsigned int bytes;

    bytes = size + 3 & -4;
    g_gtmenu_cd_read_bytes_rem = bytes;
    g_gtmenu_cd_read_dst_ptr = dst;
    return (bytes + 0x7ff) >> 11;
}
