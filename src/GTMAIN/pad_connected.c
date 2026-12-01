unsigned char *pad_raw_buffer();

int pad_connected(int port)
{
    return *pad_raw_buffer(port << 2) == 0;
}
