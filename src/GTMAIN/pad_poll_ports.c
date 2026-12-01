/* Polls both pad ports: refreshes each connected pad's actuators (all four on
 * a multitap) and returns the connected and multitap bits. */
extern char g_gtmain_pad_snapshot_buf[];
int player_pad_update_actuators();

/* kept: the plain for-loop form compiles differently; cause not established */
int pad_poll_ports(int state)
{
    unsigned int port;
    int connected;
    int snapshot;
    int one;
    int multitap_id;
    int buf;
    int slot;
    int chan;
    int i;

    port = 0;
    connected = 0;
    snapshot = (int)g_gtmain_pad_snapshot_buf;
    one = 1;
    multitap_id = 0x80;
    do {
        *(char *)(state + (port << 3) + 0x10) = 0;
        buf = (port << 6) + snapshot;
        if (*(unsigned char *)buf == 0) {
            connected |= one << (port + 8);
            slot = port << 2;
            chan = port << 4;
            if ((*(unsigned char *)(buf + 1) & 0xf0) != multitap_id) {
                connected |= player_pad_update_actuators(state, chan, slot);
            } else {
                connected |= one << (port + 10);
                i = 0;
                do {
                    connected = connected | player_pad_update_actuators(state, chan, slot);
                    ++i;
                    ++slot;
                    ++chan;
                } while ((unsigned char)(i < 4) != 0);
            }
        }
        ++port;
    } while ((unsigned char)((unsigned int)port < 2) != 0);
    return connected;
}
