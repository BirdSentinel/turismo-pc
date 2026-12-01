#if defined(VERSION_US) || defined(VERSION_EU)
int PadGetState(int port);

int pad_port_settled(int port)
{
    int bit = port & 4;

    switch (PadGetState((port ^ bit) | (bit << 2))) {
    case 0:
    case 2:
    case 6:
        return 1;
    default:
        return 0;
    }
}
#endif
