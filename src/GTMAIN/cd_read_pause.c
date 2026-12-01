int CdReadyCallback();
int CdControlF();
void cd_read_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}
