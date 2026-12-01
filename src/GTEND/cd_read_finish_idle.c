extern int g_gtend_cd_cmd_state;
int cd_idle_sync_callback();
int CdSyncCallback();
int CdReadyCallback();
int cd_read_finish_idle(void)
{
    CdSyncCallback((int)cd_idle_sync_callback);
    CdReadyCallback(0);
    *(char *)&g_gtend_cd_cmd_state = 0;
    return 0;
}
