int xa_is_stream_state(int state)
{
    int v1;

    if (state == 0 || (unsigned char)((unsigned int)(state - 0x9) < 0xa) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    return v1;
}
