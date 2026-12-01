/* Sets where a CD read copies to and how many bytes (rounded up to words); returns the sectors that takes. */
extern unsigned int g_gtos_cd_read_rem_bytes;
extern char *g_gtos_cd_read_dst_ptr;

int cd_read_set_target(char *dst, int size)
{
    int bytes;

    bytes = (size + 3) & ~3;
    g_gtos_cd_read_rem_bytes = bytes;
    g_gtos_cd_read_dst_ptr = dst;
    return (unsigned int)(bytes + 0x7ff) >> 11;
}
