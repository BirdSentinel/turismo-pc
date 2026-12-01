extern unsigned char g_gtos_cd_subrequest_state;
int xa_get_status();

int xa_stream_request_stop(void)
{
    g_gtos_cd_subrequest_state = 2;
    return xa_get_status(1);
}
