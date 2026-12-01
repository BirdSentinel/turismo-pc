int mc_decode_event_status(int a0)
{
    if (a0 & 0x22) {
        return 2;
    }
    if (a0 & 0x44) {
        return 3;
    }
    if (a0 & 0x88) {
        return 4;
    }
    if (a0 & 0x11) {
        return 1;
    }
    return 0;
}
