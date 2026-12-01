extern int k_gtmain_transmission_left_rect;

void xa_stream_set_mode(int mode)
{
    *(char *)&k_gtmain_transmission_left_rect = (char)(mode ^ 0x68);
}
