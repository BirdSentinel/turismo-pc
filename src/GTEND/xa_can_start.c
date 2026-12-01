int xa_can_start(int state)
{
    if (state == 0 || (state >= 9 && state <= 18)) {
        return 1;
    }
    return 0;
}
