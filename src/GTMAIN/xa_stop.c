/* XA streaming: ask the stream to stop and, when WAIT is set, wait until the drive is idle. */
int cd_check_xa_status();
void xa_request_stop();

void xa_stop(int wait)
{
    xa_request_stop();
    if (wait != 0) {
        do {
        } while (cd_check_xa_status(0) != 0);
    }
}
