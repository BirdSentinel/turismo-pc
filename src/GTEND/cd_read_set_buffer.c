/* Sets where the next CD read stores its data and how many bytes it takes;
   returns the length in 2048-byte sectors. */

extern unsigned int g_gtend_cd_read_remain;
extern char *g_gtend_cd_read_dst_ptr;

int cd_read_set_buffer(char *dst, int size)
{
    unsigned int len;

    len = (size + 3) & ~3;
    g_gtend_cd_read_remain = len;
    g_gtend_cd_read_dst_ptr = dst;
    return (len + 2047) / 2048;
}
