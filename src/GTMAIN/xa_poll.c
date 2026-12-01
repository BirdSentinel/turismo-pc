/* XA streaming: poll the stream; 0 once the drive is idle. */
int cd_check_xa_status();
int xa_poll(void)
{
    return cd_check_xa_status(1);
}
