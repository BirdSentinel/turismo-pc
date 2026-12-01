extern int g_gtmain_cd_read_rem_bytes;
extern int g_gtmain_cd_read_dst_ptr;

int cd_set_read_buffer(int dst_buf, int byte_len)
{
    int v1;

    v1 = byte_len + 3 & -4;
    g_gtmain_cd_read_rem_bytes = v1;
    g_gtmain_cd_read_dst_ptr = dst_buf;
    return (unsigned int)(v1 + 0x7ff) >> 0xb;
}
