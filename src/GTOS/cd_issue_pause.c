int CdReadyCallback();
int CdControlF();
void cd_issue_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}
