#if defined(VERSION_US) || defined(VERSION_EU)
/* Whether one of the eight controller ports has settled: nothing connected, or a state libpad stays in. */
int PadGetState(int port);
int pad_port_settled(int port)
{
    int tap = port & 4;

    switch (PadGetState((port ^ tap) | (tap << 2))) {
    case 0:
    case 2:
    case 6:
        return 1;
    default:
        return 0;
    }
}
#endif
