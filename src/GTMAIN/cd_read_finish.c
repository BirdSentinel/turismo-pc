extern int g_gtmain_cd_active_cmd_state;
int cd_default_sync_cb();
int CdSyncCallback();
int CdReadyCallback();
int cd_read_finish(void)
{
    CdSyncCallback((int)cd_default_sync_cb);
    CdReadyCallback(0);
    *(char *)&g_gtmain_cd_active_cmd_state = 0;
    return 0;
}
