extern int g_gtos_cd_read_error_flag;
int xa_stream_sync_cb();
void xa_stream_ready_cb(unsigned char status, unsigned char *result);
int CdSyncCallback();
int CdReadyCallback();

void xa_install_callbacks_jp(void)
{
    *(char *)&g_gtos_cd_read_error_flag = 0;
    CdSyncCallback((int)xa_stream_sync_cb);
    CdReadyCallback((int)xa_stream_ready_cb);
}
