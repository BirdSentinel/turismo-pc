int xa_get_status();
int xa_stream_request_stop();

void cd_pause(int wait)
{
    xa_stream_request_stop();
    if (wait != 0) {
        while (xa_get_status(0) != 0) {
        }
    }
}
