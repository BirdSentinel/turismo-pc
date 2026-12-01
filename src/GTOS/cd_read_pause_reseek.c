extern int cd_pending_cmd;
void cd_issue_pause();
int cd_read_pause_reseek(void)
{
    cd_issue_pause();
    *(char *)&cd_pending_cmd = 2;
    return 2;
}
