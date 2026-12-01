extern unsigned char g_gtend_cd_pending_req;
int xa_poll_state();

void xa_request_stop(void)
{
    g_gtend_cd_pending_req = 2;
    xa_poll_state(1);
}
