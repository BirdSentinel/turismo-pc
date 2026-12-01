extern int cd_pending_cmd;
void cd_issue_pause();
int cd_read_pause_stop(void)
{
    cd_issue_pause();
    *(char *)&cd_pending_cmd = 1;
    return 1;
}
