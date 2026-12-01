extern int g_boot_cd_io_state;
int cd_idle_sync_cb();
int CdSyncCallback();
int CdReadyCallback();

int cd_set_idle(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&g_boot_cd_io_state = 0;
    return 0;
}
