extern int cd_pending_cmd;
void cd_idle_sync_cb();
int CdSyncCallback();
int CdReadyCallback();
int cd_read_finish(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&cd_pending_cmd = 0;
    return 0;
}
