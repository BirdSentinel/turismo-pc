int xa_get_status();

int xa_poll_status(void)
{
    return xa_get_status(1);
}
